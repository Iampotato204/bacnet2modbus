No LLM was used at any stage of creation of this thesis, including research
# bacnet2modbus

Start a simulated (BACnet server) gateway device with specified Device Object Instance that passes translated requests to MODBUS devices


# How this works
- BACnet object - MODBUS property config is loaded
- BACnet server is started, and it exposes several runtime-declared objects based on that config
- Callback of those objects create temporary TCP clients to query respective MODBUS device properties
- Received value is encoded as Process_Value of requested object (and sent to requester)

# Installation
- Clone project
- Libraries: (nothing needs to be done by default, you can skip this step)
    - Download and build static bacnet-stack library [https://github.com/bacnet-stack/bacnet-stack] (bundled with project, but you can replace it)
    - (komihash [https://github.com/avaneev/komihash] is a header library, also bundled)
- Create empty build directory, and specify it as CMake target (run cmake)
- Running make in build directory produces "bacnet2modbus binary", that is our desired gateway

# Usage
- Edit system config ("program_connection_config.csv" by default) to match your interface (inet addr) you want to start gateway on. Originally, library autoselected one it thought was more likely, which is not the case for me, as it started on my wifi, while i had my machine connethed to bacnet network through the ethernet.
    - Could be "eth0" on Linux, find yours with "ifconfig"/"ip a"
    - Haven't yet found analogous parameter in Microsoft Windows OS, or a way bacnet-stack library handles them. It just does networking internally with no clear way to set it up.
    - For now, I to run bacnet2modbus on MS Windows, one would need to use WSL or Docker
