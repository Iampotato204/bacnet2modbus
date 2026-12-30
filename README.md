No LLM was used at any stage of creation of this thesis, including research
# bacnet2modbus

Start a simulated (BACnet server) gateway device with specified Device Object Instance that passes translated requests to MODBUS devices


# How this works
- BACnet object - MODBUS property config is loaded
- BACnet server is started, and it exposes several runtime-declared objects based on that config
- Callback of those objects create temporary TCP clients to query respective MODBUS device properties
- Received value is encoded as Process_Value of requested object

# Installation
- Clone project
- Download and build static bacnet-stack library [https://github.com/bacnet-stack/bacnet-stack] (not applicable yet, bundled with project, but you can replace it)
- (komihash [https://github.com/avaneev/komihash] is a header library, also bundled)
- Create empty build directory, and specify it as CMake target (run cmake)
- Running make in build directory produces "bacnet2modbus binary", that is our desired gateway
