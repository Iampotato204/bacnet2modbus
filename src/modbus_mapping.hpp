#include <cstring> // memset
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <iostream>
#include <fstream>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#ifndef MODBUS_MAPPINGS_H
#define MODBUS_MAPPINGS_H

#define PROGRAM_CONFIG_FILE "program_connection_config.csv"

#define MODBUS_TCP_ADU_LEN size_t(260)
#define TCP_ADU_LEN size_t(260)
#define MODBUS_MBAP_HEADERS_LEN size_t(7)
#define MBAP_HEADERS_LEN size_t(7)
// 1 byte func code
#define MODBUS_DATA_LEN size_t(252)
#define MODBUS_PDU_LEN size_t(MODBUS_DATA_LEN+1) //253

#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"

// #define ANSI_R "\x1b[31m"
// #define ANSI_G "\x1b[32m"
// #define ANSI_B "\x1b[34m"
// #define ANSI_C "\x1b[36m"
// #define ANSI_M "\x1b[35m"
// #define ANSI_Y "\x1b[33m"
// #define ANSI_U "\x1b[0m"

class ANSI{
public:
	static char R[6];
	static char G[6];
	static char B[6];
	static char C[6];
	static char M[6];
	static char Y[6];
	static char U[5];
	// redefine colours to be blank
	static void clean();
};

#define ANSI_R(str) ANSI::R, str, ANSI::U
#define ANSI_G(str) ANSI::G, str, ANSI::U
#define ANSI_B(str) ANSI::B, str, ANSI::U
#define ANSI_C(str) ANSI::C, str, ANSI::U
#define ANSI_M(str) ANSI::M, str, ANSI::U
#define ANSI_Y(str) ANSI::Y, str, ANSI::U

enum FunctionCodes : uint8_t {
	read_coils=0x01,
	read_discrete=0x02,
};

struct TcpAdu{
	// byte mbap_headers[MBAP_HEADERS_LEN];
	uint16_t transaction_identifier; //hilo // client init, server copy
	uint16_t protocol_identifier = 0x0000;
	// length includes unit_identifier, function_code and data len
	uint16_t length; // client init(request), server init(responce)
	uint8_t unit_identifier; // client init, server copy
	// byte modbus_pdu[1+MODBUS_DATA_LEN];
	uint8_t function_code;
	uint8_t modbus_data[MODBUS_DATA_LEN];
};

void setMbapIdentifiers(TcpAdu* target,
	uint16_t transaction_identifier,
	// unsigned short int protocol_identifier,
	// unsigned short int length,
	uint8_t unit_identifier
);

void memzero_modbus_data(TcpAdu* target);

// struct MbapHeader{
// };

class Config{
private:
		// static Config* instance;
public:
	// if it gets stored as 0x0100, byteswap is needed, modbus is hilo
	static bool requireSwap;
	static uint16_t byteswap16(uint16_t val);
	static std::string bacnet_controller_addr;
	static uint16_t bacnet_controller_port;
	static int conf_read();
	static int conf_write_default();
};


// 1 byte code + map the data
namespace pdu_maps{
	// struct p_func{ byte function_code;};
	namespace data_access{
		// read_discrete_inputs
		struct ReadDiscreteInputsReq{
			// uint8_t function_code=0x02;
			uint16_t starting_addr;
			uint16_t quantity; //up to 0x07D0 (2000)
		};
		struct ReadDiscreteInputsResp{
			// uint8_t function_code=0x02;
			uint8_t byte_count;
			uint8_t quantity_of_coils[MODBUS_DATA_LEN-1]; //up to 0x07D0 (2000)
		};
	}
	namespace diagnostics{
		
	}
};

// int main(){
	// printf("%d",FunctionCodes::read_coils);
// }
#endif
