// Modbus master is tcp client
#include <cstring> // memset
// #include <bit> //endian
#include <iostream>
#include <stdio.h>
#include <vector>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip.h> //provides sockaddr_in types
#include <arpa/inet.h> //inet_aton
#include <unistd.h> // fd close

#include "modbus_mapping.hpp"


#define MODBUS_PORT uint16_t(502)
#define DEFAULT_IP "192.168.0.101"
#define COMMENT_SINGLE_ADDR //target single (default) ip for now

// #pragma warning disable "-Wunused-parameter"
// #pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"

// if it gets stored as 0x0100, byteswap is needed, modbus is hilo
const bool requireSwap = (uint8_t)((uint16_t(0x0001)/0x100));

// void forceBigEndian16(unsigned char* first_target_byte, unsigned short int val){
	// first_target_byte[0]=val>>8;
	// first_target_byte[0]=char(val/0x100);
	// first_target_byte[1]=char(val%0x100);
	// *first_target_byte=0x00;
	// first_target_byte[1]=0x00;
// }
uint16_t byteswap16(uint16_t val){ // rotl/rotr 8
	//if val was int, its cheaper to do "val%0x100*0x100+val/0x100", as compiler would not have to perform safe casts or smth
	// better leave like this, otherwise compiler does not optimize to rotl (rol di, 8)
	if (requireSwap){
		uint16_t res;
		((uint8_t*)(&res))[0] = uint8_t(val/0x100);
		((uint8_t*)(&res))[1] = uint8_t(val%0x100);
		return res;
	}
	else{
		return val;
	}
}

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




// std::vector<std::pair<int /*tcp_server_fd*/,int /*tcp_client_fd*/>> modbus_clients;
// modbus_clients.push_back(std::pair<int,int>(1,1));
int discover_clients(int starting_4th_octet_val, int max_detect, std::vector<std::pair<int,int>> * modbus_master_sockets_list){
	return 0;
}

void hexlog(void* buf, int len){
	for (int i=0; i<len; i++){
		std::fprintf(stderr,"%02X ",((uint8_t*)buf)[i]);
		if ((i+1)%8==0)
			std::fprintf(stderr,"_ ");
		if ((i+1)%16==0)
			std::fprintf(stderr,"\n");
	}
	std::fprintf(stderr,"\n");
}

void test_request(){
	struct TcpAdu request;
	pdu_maps::data_access::ReadDiscreteInputsReq* request_data;
	
	((uint8_t*)(&request))[0]=uint8_t(0xF0);
	((uint8_t*)(&request))[1]=uint8_t(0xF1);
	((uint8_t*)(&request))[2]=uint8_t(0xF2);
	((uint8_t*)(&request))[3]=uint8_t(0xF3);
	((uint8_t*)(&request))[4]=uint8_t(0xF4);
	((uint8_t*)(&request))[5]=uint8_t(0xF5);
	((uint8_t*)(&request))[6]=uint8_t(0xF6);
	((uint8_t*)(&request))[7]=uint8_t(0xF7);
	((uint8_t*)(&request))[8]=uint8_t(0xF8);
	((uint8_t*)(&request))[9]=uint8_t(0xF9);
	hexlog(&request,14);
	request_data = (pdu_maps::data_access::ReadDiscreteInputsReq*)((&request)->modbus_data);
	setMbapIdentifiers(&request, byteswap16(0x0002), 0x69);
	request.function_code=0x02;
	request_data->starting_addr=byteswap16(0x0013);
	request_data->quantity=byteswap16(0x0013);
	request.length=byteswap16(sizeof(request.unit_identifier)+sizeof(pdu_maps::data_access::ReadDiscreteInputsReq));
	hexlog(&request,14);
}

// using pdu_maps::data_access;
// int communicate_with_single
int main (int argc, char** argv){
	Config::conf_read();
	// std::fprintf(stderr,"%02X \n",FunctionCodes::read_coils);
	// once again - it's a tcp (>client<)
	int modbus_master_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); //ip(7), 0
	struct sockaddr_in modbus_client_addr;
	// struct TcpAdu tcp_msg_buf;
	struct TcpAdu request, response;
	//could be optimized away ig
	memzero_modbus_data(&request);
	ssize_t received_msg_size=0, sendcode;
	
	// to try pinging all addresses on this subnet in future
	// reference of struct passed to bind(2)
	// struct sockaddr_in {
		// sa_family_t    sin_family; /* address family: AF_INET */
		// in_port_t      sin_port;   /* 16 bit port in network byte order */
		// struct in_addr sin_addr;   /* 32 bit port IPv4 internet address */
		// //8 byte zero padding
	// };
	

	COMMENT_SINGLE_ADDR
	// describe tcp protocol address
	// to ensure padding after cast - meaning to clear padding without accessing padding var
	std::memset(&modbus_client_addr,0,sizeof(modbus_client_addr));
	modbus_client_addr.sin_family=AF_INET;
	modbus_client_addr.sin_port=htons(MODBUS_PORT);
	inet_aton(DEFAULT_IP, (in_addr*) &(modbus_client_addr.sin_addr.s_addr));
	// modbus_client_addr.sin_addr.s_addr=htonl(INADDR_ANY); //0.0.0.0, server
	std::cout<<"trying to connect to addr:"<<std::endl<<
		modbus_client_addr.sin_family<<"["<<sizeof(sa_family_t)<<"],"<<
		inet_ntoa(* (in_addr*) &(modbus_client_addr.sin_addr.s_addr))<<"["<<sizeof(modbus_client_addr.sin_addr)<<"],"<<
		ntohs(modbus_client_addr.sin_port)<<"["<<sizeof(in_port_t)<<"],"<<
		sizeof(modbus_client_addr)<<"bytes total"<<std::endl;

	// connect(2) hangs when trying to connect, soooo i like have to do some timeout
	// connect(7, {AF_INET, htons(80), inet_addr("192.168.0.101")}, 16);
	if (-1 == connect(
			modbus_master_socket, 
			(struct sockaddr*) &modbus_client_addr,
			sizeof(modbus_client_addr))
	){
		std::cout<<"fail"<<std::endl;
		close(modbus_master_socket);
	}else{
		std::cout<<"success"<<std::endl;
	}

		
	COMMENT_SINGLE_ADDR
	// std::fprintf(stderr,"%.*s",received_msg_size,tcp_msg_buf.modbus_data);
	// tcp_msg_buf.modbus_pdu[0]=0;
	pdu_maps::data_access::ReadDiscreteInputsReq* request_data = (pdu_maps::data_access::ReadDiscreteInputsReq*)((&request)->modbus_data);
	// pdu_maps::data_access::ReadDiscreteInputsReq* request_data = (pdu_maps::data_access::ReadDiscreteInputsReq*)(((uint8_t*)(&request))[8]);
	setMbapIdentifiers(&request, byteswap16(0x0001), 0x69);
	request.function_code=0x02;
	request_data->starting_addr=byteswap16(0x0013);
	request_data->quantity=byteswap16(0x0013);
	request.length=byteswap16(sizeof(request.unit_identifier)+sizeof(pdu_maps::data_access::ReadDiscreteInputsReq));

	std::fprintf(stderr,"request:\n");
	hexlog(&request,MBAP_HEADERS_LEN+1+sizeof(pdu_maps::data_access::ReadDiscreteInputsReq));
	sendcode = send(modbus_master_socket, (void*)&request, MBAP_HEADERS_LEN+sizeof(request.function_code)+sizeof(pdu_maps::data_access::ReadDiscreteInputsReq),0);
	std::printf("send(2) code: %zd\n", sendcode);
	received_msg_size = recv(modbus_master_socket, (void*)&response, TCP_ADU_LEN, 0);
	// std::fprintf(stderr,"New message received: size %zd, func %d, %.*s",received_msg_size,(int)received_msg_size,tcp_msg_buf.modbus_pdu);
	std::fprintf(stderr,"New message received: size %zd, %.*s\n",received_msg_size,(int)received_msg_size,(char*)&response);
	hexlog(&response,received_msg_size);
	if (response.function_code & uint8_t(0x80)){
		//error detected
	}

	/*
	// tcp does not support broadcast and multicast
	// tcp server: bind-listen-accept
	// tcp client: connect

	

	struct sockaddr * modbus_addr = (struct sockaddr *) &modbus_client_addr;
	socklen_t peer_addr_len=sizeof(modbus_client_addr);
	
	if (-1 == bind(
		modbus_tcp_server,
		// (struct sockaddr *) &modbus_client_addr,
		modbus_addr,
		sizeof(modbus_client_addr))
	){
		perror("modbus_bind");
		close(modbus_tcp_server);
		return 1;
	} //else 0
	std::cout<<"Binded on "<<modbus_client_addr.sin_addr.s_addr<<":"<<ntohs(modbus_client_addr.sin_port)<<std::endl;
	if (-1 == listen(modbus_tcp_server,500)){
		perror("modbus_listen");
		close(modbus_tcp_server);
		return 1;
	} //else 0
	// if (-1 == accept(modbus_tcp_server,modbus_addr,&peer_addr_len)){
	uint32_t client_fd = accept(modbus_tcp_server,modbus_addr,&peer_addr_len);
	if (uint32_t(-1) == client_fd){
		perror("modbus_accept");
		close(modbus_tcp_server);
		return 1;
	} //else fd of accepted socket
	std::cout<<"Client fd: "<<client_fd<<std::endl;
	*/
	return 0;
}

