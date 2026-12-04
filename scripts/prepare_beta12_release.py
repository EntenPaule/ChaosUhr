"""Prepare/verify existing beta.1 assets offline. No network, builds, tags or pushes."""
import hashlib
import json
from pathlib import Path
import re
import subprocess
from release_safety import ReleaseSafety

ROOT = Path(__file__).resolve().parents[1]
VERSION = '2.0.12-beta.1'
BASELINE = '3f4776ce40acad2341008d960013356655fcb126'
BASE = 'https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/'
FILES = {
    'Wemos_OTA': ('esp8266', 735248, 'a1a9a5e395c977bb7c44b561ae6f980d969176d90cdd1f987d5ad17fca5c5743'),
    'ESP32_OTA': ('esp32-ota', 1910016, '938362c776c02f52cc9a5a3f93bd9bb09189babcd56b6c500e477731dda13e4c'),
    'ESP32_Factory': ('esp32-factory', 4194304, '469aec988484c0743766aa4eecc6f7b32c8125c046684144da357397f5ef42cf'),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def git(*args):
    return subprocess.check_output(['git', '-C', str(ROOT), *args])


def put(path, data):
    # Existing versioned artifacts are immutable; reruns only verify equality.
    if path.exists():
        assert path.read_bytes() == data, 'Existing prepared file differs: ' + path.name
    else:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def main():
    out = ROOT/'dist'/VERSION
    evidence = ROOT/'.pio/prepare-beta12-release'
    evidence.mkdir(parents=True, exist_ok=True)
    assert git('remote', 'get-url', 'origin').strip() == b'https://github.com/EntenPaule/ChaosUhr.git'
    assert not git('diff', 'df24fa3', '--', 'src', 'include', 'lib', 'partitions', 'platformio.ini')
    assert '#define CHAOSUHR_VERSION "'+VERSION+'"' in (ROOT/'include/firmware_version.h').read_text()
    safety = [ReleaseSafety(ROOT), ReleaseSafety(ROOT.parent.parent)]
    public = json.loads((evidence/'public-manifests.json').read_text())
    baseline = {name: git('show', BASELINE+':'+name) for name in public}
    for name in public:
        assert public[name].encode() == baseline[name], 'Public channel changed: '+name
    info = json.loads((out/('BUILD_INFO_'+VERSION+'.json')).read_text())
    images = {}
    for original, (suffix, size, digest) in FILES.items():
        data = (out/('ChaosUhr_'+VERSION+'_'+original+'.bin')).read_bytes()
        assert len(data) == size and sha(data) == digest
        if original != 'ESP32_Factory':
            assert VERSION.encode()+b'\0' in data
        for scanner in safety:
            scanner.check(data, original)
        name = 'chaosuhr-'+VERSION+'-'+suffix+'.bin'
        images[name] = data
        put(out/'release'/name, data)
    put(out/'release/SHA256SUMS.txt', ''.join(sha(data)+'  '+name+'\n' for name, data in sorted(images.items())).encode())
    # Verify factory against the same actual build metadata, every component and gap.
    metadata = json.loads((ROOT/'.pio/metadata-beta12-esp32.json').read_text())['esp32dev_public']
    components = {Path(p['path']).name: Path(p['path']) for p in metadata['extra']['flash_images']}
    components['firmware.bin'] = Path(metadata['prog_path']).with_suffix('.bin')
    expected = bytearray(b'\xff'*4194304)
    for component in info['esp32_factory_components']:
        data = components[component['file']].read_bytes()
        assert len(data) == component['bytes'] and sha(data) == component['sha256']
        offset = int(component['offset'], 0)
        expected[offset:offset+len(data)] = data
    assert bytes(expected) == images['chaosuhr-'+VERSION+'-esp32-factory.bin']
    pins_source = (ROOT/'include/display_options.h').read_text()
    arrays = re.search(r'if\(esp32\)\{for\(uint8_t p:\{([0-9,]+)\}.*?else\{for\(uint8_t p:\{([0-9,]+)\}', pins_source, re.S)
    defaults = re.search(r'value.ledPin=esp32\?(\d+):(\d+)', pins_source)
    assert arrays and defaults
    for chip, name, index in [('esp8266', 'preview.json', 2), ('esp32', 'preview-esp32.json', 1)]:
        manifest = json.loads(baseline[name])
        assert manifest['board'] == ('esp32dev' if chip == 'esp32' else 'd1_mini') and manifest['chip'] == chip
        assert manifest['supported_led_gpio'] == list(map(int, arrays[index].split(',')))
        assert manifest['led_gpio'] == int(defaults[index]) and manifest['flash_bytes'] == 4194304
        binary = 'chaosuhr-'+VERSION+('-esp32-ota.bin' if chip == 'esp32' else '-esp8266.bin')
        data = images[binary]
        limit = info['platforms'][chip]['ota_limit_bytes']
        assert len(data) <= limit and (chip != 'esp32' or (len(data)+4095)//4096*4096 <= limit)
        manifest.update(version=VERSION, prerelease=True, binary=binary, bytes=len(data), sha256=sha(data))
        put(out/'preview'/name, (json.dumps(manifest, indent=2)+'\n').encode())
        put(out/'preview'/binary, data)
        # Native production validators also reject the opposite chip and factory image.
        validator = evidence/('validator-'+chip)
        flags = ['-DESP32=1'] if chip == 'esp32' else []
        subprocess.run(['g++', '-std=c++17', *flags, '-I', str(ROOT/'include'), str(ROOT/'tests/validate_firmware_file.cpp'), '-o', str(validator), '-lcrypto'], check=True)
        other = 'chaosuhr-'+VERSION+('-esp8266.bin' if chip == 'esp32' else '-esp32-ota.bin')
        subprocess.run([str(validator), str(out/'release'/binary), str(out/'release'/other), str(out/'release'/('chaosuhr-'+VERSION+'-esp32-factory.bin'))], check=True)
    # Stable snapshots are verification input only, never staged for publication.
    for name, data in baseline.items():
        if name.startswith('stable'):
            put(evidence/name, data)
        else:
            put(evidence/name, (out/'preview'/name).read_bytes())
    assert {p.name for p in (out/'preview').iterdir()} == {'preview.json', 'preview-esp32.json', 'chaosuhr-'+VERSION+'-esp8266.bin', 'chaosuhr-'+VERSION+'-esp32-ota.bin'}
    for path in [*(out/'release').iterdir(), *(out/'preview').iterdir()]:
        for scanner in safety:
            scanner.check(path.read_bytes(), path.name)
    print('PASS immutable assets/SHA/version, factory components/gaps, both validators, pin/platform/URL policy and unchanged Stable baseline')


if __name__ == '__main__':
    main()
