#ifndef TRANSLATOR_HELPER_LIB_HPP
#define TRANSLATOR_HELPER_LIB_HPP

#include <cstring> // memset
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "komihash.h"
#define printf_komihash_const(cstr) std::printf("KEY_" cstr " = %luul, // " cstr "\n", komihash(cstr, sizeof cstr,0))

//#define PROGRAM_CONFIG_FILE "program_connection_config.csv"

//#pragma GCC diagnostic ignored "-Wunused-parameter"
//#pragma GCC diagnostic ignored "-Wunused-variable"

class ANSI{
public:
	static char R[6];
	static char G[6];
    static char Y[6];
	static char B[6];
	static char M[6];
    static char C[6];
    static char LR[6];
    static char LG[6];
    static char LY[6];
    static char LB[6];
    static char LM[6];
    static char LC[6];
	static char U[5];
	// redefine colours to be blank
	static void clean();
};

#define ANSI_R(str) ANSI::R, str, ANSI::U
#define ANSI_G(str) ANSI::G, str, ANSI::U
#define ANSI_Y(str) ANSI::Y, str, ANSI::U
#define ANSI_B(str) ANSI::B, str, ANSI::U
#define ANSI_M(str) ANSI::M, str, ANSI::U
#define ANSI_C(str) ANSI::C, str, ANSI::U
#define ANSI_LR(str) ANSI::LR, str, ANSI::U
#define ANSI_LG(str) ANSI::LG, str, ANSI::U
#define ANSI_LY(str) ANSI::LY, str, ANSI::U
#define ANSI_LB(str) ANSI::LB, str, ANSI::U
#define ANSI_LM(str) ANSI::LM, str, ANSI::U
#define ANSI_LC(str) ANSI::LC, str, ANSI::U

// if namespaces are used, it could not be imported in executable and its library
class Config{
public:
    static bool enableApduDump;
    static char PROGRAM_CONFIG_FILE[];
    // if it gets stored as 0x0100, byteswap is needed, modbus is hilo
    static bool requireSwap;
    static uint16_t byteswap16(uint16_t val);
    static uint16_t bacnetControllerPort;
    static std::string bacnetControllerAddr;
//  extern uint16_t bacnet_controller_port;
    static int conf_read();
    static int conf_write_default();

//    is used to set enum configKeys{}
    static void print_key_hashes();

//    std::unordered_map<char[],int, KomiHasher>a;
};

// use output of Config::print_key_hashes() to set
enum configKeys{
    KEY_BACNET_CONTROLLER_ADDR = 13866182497599412693ul, // BACNET_CONTROLLER_ADDR
    KEY_BACNET_CONTROLLER_PORT = 1945967017097988037ul, // BACNET_CONTROLLER_PORT
};

#endif //TRANSLATOR_HELPER_LIB_HPP
