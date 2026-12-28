#ifndef MODBUS_MAPPINGS_HPP
#define MODBUS_MAPPINGS_HPP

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

#define MODBUS_TCP_ADU_LEN size_t(260)
#define TCP_ADU_LEN size_t(260)
#define MODBUS_MBAP_HEADERS_LEN size_t(7)
#define MBAP_HEADERS_LEN size_t(7)
// 1 byte func code
#define MODBUS_DATA_LEN size_t(252)
#define MODBUS_PDU_LEN size_t(MODBUS_DATA_LEN+1) //253

#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"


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

// 1 byte code + map the data
namespace modbus_pdu_maps{
    // struct p_func{ byte function_code;};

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
};

// int main(){
	// printf("%d",FunctionCodes::read_coils);
// }
#endif //MODBUS_MAPPINGS_HPP
