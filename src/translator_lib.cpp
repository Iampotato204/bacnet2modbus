#include "modbus_mapping.hpp"

char ANSI::R[] = "\x1b[31m";
char ANSI::G[] = "\x1b[32m";
char ANSI::B[] = "\x1b[34m";
char ANSI::C[] = "\x1b[36m";
char ANSI::M[] = "\x1b[35m";
char ANSI::Y[] = "\x1b[33m";
char ANSI::U[] = "\x1b[0m";

void ANSI::clean(){
	const char tmp[] = "";
	strcpy(ANSI::R, tmp);
	strcpy(ANSI::G, tmp);
	strcpy(ANSI::B, tmp);
	strcpy(ANSI::C, tmp);
	strcpy(ANSI::M, tmp);
	strcpy(ANSI::Y, tmp);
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

void setMbapIdentifiers(TcpAdu* target,
	uint16_t transaction_identifier,
	// unsigned short int protocol_identifier,
	// unsigned short int length,
	uint8_t unit_identifier
){
	target->transaction_identifier=transaction_identifier;
	// forceBigEndian16((unsigned char*)(&(target->transaction_identifier)),transaction_identifier);
	target->protocol_identifier=0x0000;
	// target->length=length;
	target->unit_identifier=unit_identifier;
}

void memzero_modbus_data(TcpAdu* target){
	std::memset(target->modbus_data,0,MODBUS_DATA_LEN);
}


bool Config::requireSwap = (uint8_t)((uint16_t(0x0001)/0x100));
std::string Config::bacnet_controller_addr = std::string("192.168.0.100");
uint16_t Config::bacnet_controller_port=47808;


	// Config(){};
int Config::conf_read(){
	// std::cout<<"config read started\n";
	// int global_config_fd = open(PROGRAM_CONFIG_FILE, O_CLOEXEC | O_CREAT, 00666); //S_IRUSR|S_IWUSR (600)etc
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
        if(key=="BACNET_CONTROLLER_ADDR"){
        	Config::bacnet_controller_addr=val;
        }
        if(key=="BACNET_CONTROLLER_PORT"){
        	Config::bacnet_controller_port=stol(val);
        }
    }
	
	return 0;
};

int Config::conf_write_default(){
	close(open(PROGRAM_CONFIG_FILE, O_CLOEXEC | O_CREAT, 00666)); //S_IRUSR|S_IWUSR (600)etc
	return 0;
}
