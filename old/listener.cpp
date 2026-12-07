#include <stdio.h>
#include <cstring> // memset
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip.h> //provides sockaddr_in types
#include <unistd.h> // fd close
#define MODBUS_PORT uint16_t(502)

// #pragma warning disable "-Wunused-parameter"
// #pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"

int main (int argc, char** argv){
	// struct sockaddr_in {
		// sa_family_t    sin_family; /* address family: AF_INET */
		// in_port_t      sin_port;   /* 16 bit port in network byte order */
		// struct in_addr sin_addr;   /* 32 bit port IPv4 internet address */
		// //8 byte zero padding
	// };
	struct sockaddr_in modbus_inet_addr;
	std::memset(&modbus_inet_addr,0,sizeof(modbus_inet_addr)); //to ensure padding after cast
	modbus_inet_addr.sin_family=AF_INET;
	modbus_inet_addr.sin_port=htons(MODBUS_PORT);
	modbus_inet_addr.sin_addr.s_addr=htonl(INADDR_ANY); //0.0.0.0
	std::cout<<"sockaddr_in struct: "<<modbus_inet_addr.sin_family<<"["<<sizeof(sa_family_t)<<"],"<<modbus_inet_addr.sin_port<<"(LE)["<<sizeof(in_port_t)<<"]"<<std::endl;
	struct sockaddr * modbus_addr = (struct sockaddr *) &modbus_inet_addr;
	int modbus_tcp_server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); //ip(7), 0
	socklen_t peer_addr_len=sizeof(modbus_inet_addr);
	
	if (-1 == bind(
		modbus_tcp_server,
		// (struct sockaddr *) &modbus_inet_addr,
		modbus_addr,
		sizeof(modbus_inet_addr))
	){
		perror("modbus_bind");
		close(modbus_tcp_server);
		return 1;
	} //else 0
	std::cout<<"Binded on "<<modbus_inet_addr.sin_addr.s_addr<<":"<<ntohs(modbus_inet_addr.sin_port)<<std::endl;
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
	return 0;
}

