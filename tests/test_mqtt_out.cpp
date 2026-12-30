// Exercise the same espMqttClient allocators as the ESP8266 using a simulated largest block.
#include "Packets/Packet.h"
#include <cassert>
#include <cstdio>
using namespace espMqttClientInternals;
using espMqttClientTypes::Error;

static void check(size_t block, bool accepted) {
  ESP.largest = block;
  auto expected = accepted ? Error::SUCCESS : Error::OUT_OF_MEMORY;
  Error result = Error::SUCCESS;
  const uint8_t payload[] = "{\"version\":\"2.1.0\",\"rssi\":-45,\"heap\":17500}";
  Packet publish(result, 1, "test/state", payload, sizeof(payload)-1, 0, true);
  assert(result == expected && (publish.data(0) != nullptr) == accepted);
  Packet ping(result, PacketType.PINGREQ);
  assert(result == expected && (ping.size() == 2) == accepted);
  Packet subscribe(result, 1, "test/weather", 0);
  assert(result == expected && (subscribe.data(0) != nullptr) == accepted);
}
int main() {
  static_assert(EMC_MIN_FREE_MEMORY == 8192, "Wemos needs a bounded MQTT allocation guard");
  check(0,false);
  check(EMC_MIN_FREE_MEMORY-1,false);
  check(EMC_MIN_FREE_MEMORY,true);
  check(12000,true);
  check(15688,true);
  puts("PASS MQTT ESP8266: publish, ping and subscribe with 8 KiB guard and small heap");
}
