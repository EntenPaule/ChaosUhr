// Current shared updater module and immutable historical HTML releases.
module.exports=text=>(text.match(/R"OTAJS\(([\s\S]*?)\)OTAJS"/)||text.match(/<script>([\s\S]*?)<\/script>/))[1].replace(/chaosSessionStart\(\);\s*$/,'');
