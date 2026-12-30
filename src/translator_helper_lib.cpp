//#include "modbus_mapping.hpp"
#include "translator_helper_lib.hpp"

char ANSI::R[] = "\x1b[31m";
char ANSI::G[] = "\x1b[32m";
char ANSI::Y[] = "\x1b[33m";
char ANSI::B[] = "\x1b[34m";
char ANSI::M[] = "\x1b[35m";
char ANSI::C[] = "\x1b[36m";
char ANSI::LR[] = "\x1b[91m";
char ANSI::LG[] = "\x1b[92m";
char ANSI::LY[] = "\x1b[93m";
char ANSI::LB[] = "\x1b[94m";
char ANSI::LM[] = "\x1b[95m";
char ANSI::LC[] = "\x1b[96m";
char ANSI::U[] = "\x1b[0m";

void ANSI::clean(){
    ANSI::R[0]='\0';
    ANSI::G[0]='\0';
    ANSI::Y[0]='\0';
    ANSI::B[0]='\0';
    ANSI::M[0]='\0';
    ANSI::C[0]='\0';
    ANSI::LR[0]='\0';
    ANSI::LG[0]='\0';
    ANSI::LY[0]='\0';
    ANSI::LB[0]='\0';
    ANSI::LM[0]='\0';
    ANSI::LC[0]='\0';
};

uint16_t Config::byteswap16(uint16_t val){ // rotl/rotr 8
	//if val was int, its cheaper to do "val%0x100*0x100+val/0x100", as compiler would not have to perform safe casts or smth
	// better leave like this, otherwise compiler does not optimize to rotl (rol di, 8)
    if (Config::requireSwap){
		uint16_t res;
		((uint8_t*)(&res))[0] = uint8_t(val/0x100);
		((uint8_t*)(&res))[1] = uint8_t(val%0x100);
		return res;
	}
	else{
		return val;
	}
}

char Config::PROGRAM_CONFIG_FILE[] = "program_connection_config.csv";
bool Config::enableApduDump=true;
bool Config::requireSwap = (uint8_t)((uint16_t(0x0001)/0x100));
std::string Config::bacnetControllerAddr = std::string("192.168.0.100");
uint16_t Config::bacnetControllerPort=47808;

int Config::conf_read(){
    // std::cout<<"config read started\n";
    // int global_config_fd = open(PROGRAM_config_FILE, O_CLOEXEC | O_CREAT, 00666); //S_IRUSR|S_IWUSR (600)etc
    // FILE* global_config = fdopen(global_config_fd,"r");
    {std::ifstream global_config(PROGRAM_CONFIG_FILE);
    if (!global_config.is_open()) {
        std::printf("%sFailed to open config file named '%s', creating default config%s\n", ANSI_R(PROGRAM_CONFIG_FILE));
        Config::conf_write_default();
    }}
    std::ifstream global_config(PROGRAM_CONFIG_FILE);
    if (!global_config.is_open()) {
        std::printf("%sFailed to create and open config file named '%s'%s\n", ANSI_R(PROGRAM_CONFIG_FILE));
        return 1;
    }
    std::printf("Parsing config file named '%s'\n", PROGRAM_CONFIG_FILE);
    
	std::string line;
    std::hash<std::basic_string<char>> hasher;
    int lineNo = 1;
    while (std::getline(global_config, line)) {
        // std::printf(ANSI_G "%d: %s\n" ANSI_U,lineNo++,line.c_str());
        int d1 = line.find(',',0);
        std::string key = line.substr(0,d1);
        int d2 = line.find(',',d1+1);
        std::string val = line.substr(d1+1,d2-d1);
        std::printf("%s%s: %s" "%s%s%s\n",
        	ANSI_B(key.c_str()),
            ANSI_M(val.c_str()));
        // komihash does not provide constexpressions,
        // cant use fo case statements
        switch(komihash_seedless(key.c_str(),d1)){
            case KEY_BACNET_CONTROLLER_ADDR: //"BACNET_CONTROLLER_ADDR"
                Config::bacnetControllerAddr=val;
                break;
            case KEY_BACNET_CONTROLLER_PORT: //"BACNET_CONTROLLER_PORT"
                Config::bacnetControllerPort=stol(val);
                break;
        }
    }
	
	return 0;
};

int Config::conf_write_default(){
    close(open(PROGRAM_CONFIG_FILE, O_CLOEXEC | O_CREAT, 00666)); //S_IRUSR|S_IWUSR (600)etc
	return 0;
}

void Config::print_key_hashes(){
    printf_komihash_const("BACNET_CONTROLLER_ADDR");
    printf_komihash_const("BACNET_CONTROLLER_PORT");
    printf("\n");
}

