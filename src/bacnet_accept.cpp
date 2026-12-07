// Modbus master is tcp client
#include <cstring> // memset
// #include <bit> //endian
#include <iostream>
#include <stdio.h>
#include <vector>

#include <sys/types.h> //open
#include <sys/stat.h>
#include <fcntl.h>

#include <sys/socket.h>
#include <netinet/ip.h> //provides sockaddr_in types
#include <arpa/inet.h> //inet_aton
#include <unistd.h> // fd close

#include "modbus_mapping.hpp"
#include "bacnet/bacdef.h"
#include "bacnet/bacstr.h"
#include "bacnet/version.h"
#include "bacnet/basic/binding/address.h"
#include "bacnet/basic/object/device.h"
#include "bacnet/basic/sys/filename.h"

#define MODBUS_PORT uint16_t(502)
#define DEFAULT_IP "192.168.0.101"
#define COMMENT_SINGLE_ADDR //target single (default) ip for now

// #pragma warning disable "-Wunused-parameter"
// #pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"


#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
/* BACnet Stack defines - first */
#include "bacnet/bacdef.h"
/* BACnet Stack API */
#include "bacnet/apdu.h"
#include "bacnet/bacdcode.h"
#include "bacnet/bactext.h"
#include "bacnet/dcc.h"
#include "bacnet/getevent.h"
#include "bacnet/iam.h"
#include "bacnet/npdu.h"
#include "bacnet/version.h"
/* some demo stuff needed */
#include "bacnet/basic/binding/address.h"
#include "bacnet/basic/services.h"
#include "bacnet/basic/sys/filename.h"
#include "bacnet/basic/sys/mstimer.h"
#include "bacnet/basic/tsm/tsm.h"
#include "bacnet/datalink/datalink.h"
#include "bacnet/datalink/dlenv.h"
#include "bacnet/datetime.h"
/* include the device object */
#include "bacnet/basic/object/device.h"
/* objects that have tasks inside them */
#if (BACNET_PROTOCOL_REVISION >= 14)
#include "bacnet/basic/object/lo.h"
#include "bacnet/basic/object/channel.h"
#endif
#if (BACNET_PROTOCOL_REVISION >= 24)
#include "bacnet/basic/object/color_object.h"
#include "bacnet/basic/object/color_temperature.h"
#endif
#include "bacnet/basic/object/lc.h"
#include "bacnet/basic/object/trendlog.h"
#include "bacnet/basic/object/structured_view.h"
#include "bacnet/basic/object/bacfile.h"


static BACNET_WRITE_GROUP_NOTIFICATION Write_Group_Notification = { 0 };/* task timer for various BACnet timeouts */
static struct mstimer BACnet_Task_Timer;
/* task timer for TSM timeouts */
static struct mstimer BACnet_TSM_Timer;
/* task timer for address binding timeouts */
static struct mstimer BACnet_Address_Timer;
/* task timer for objects */
static struct mstimer BACnet_Object_Timer;
/** Buffer used for receiving */
static uint8_t Rx_Buf[MAX_MPDU] = { 0 };

// void forceBigEndian16(unsigned char* first_target_byte, unsigned short int val){
	// first_target_byte[0]=val>>8;
	// first_target_byte[0]=char(val/0x100);
	// first_target_byte[1]=char(val%0x100);
	// *first_target_byte=0x00;
	// first_target_byte[1]=0x00;
// }
// uint16_t byteswap16(uint16_t val){ // rotl/rotr 8
	// //if val was int, its cheaper to do "val%0x100*0x100+val/0x100", as compiler would not have to perform safe casts or smth
	// // better leave like this, otherwise compiler does not optimize to rotl (rol di, 8)
	// if (Config::requireSwap){
		// uint16_t res;
		// ((uint8_t*)(&res))[0] = uint8_t(val/0x100);
		// ((uint8_t*)(&res))[1] = uint8_t(val%0x100);
		// return res;
	// }
	// else{
		// return val;
	// }
// }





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
	setMbapIdentifiers(&request, Config::byteswap16(0x0002), 0x69);
	request.function_code=0x02;
	request_data->starting_addr = Config::byteswap16(0x0013);
	request_data->quantity = Config::byteswap16(0x0013);
	request.length = Config::byteswap16(sizeof(request.unit_identifier)+sizeof(pdu_maps::data_access::ReadDiscreteInputsReq));
	hexlog(&request,14);
}

// int parse_config(){
	// int global_config_fd = open(PROGRAM_CONFIG_FILE, O_CLOEXEC | O_CREAT, 00666); //S_IRUSR|S_IWUSR (600)etc
	// 
	// return 0;
// }

// using pdu_maps::data_access;
// int communicate_with_single
static void param_help(const char *filename)
{
    printf("%sUsage:%s %s [%sDEVICE_ID%s]\n", ANSI_R(filename), ANSI::G,ANSI::U);
           "123456789012345678901234567890123456789012345678901234567890123456789012345678\n";
    printf("Start a simulated (BACnet server) gateway device with (Device Object Instance)=%sDEVICE_ID%s that passes translated requests to MODBUS devices\n\n",ANSI::G,ANSI::U);

    printf("Options:\n");
	       "  %s--%-10s%s 123456789012345678901234567890123456789012345678901234567890123\n";
	printf("  %s--%-10s%s show this message\n",
		ANSI_R("help"));
	printf("  %s--%-10s%s disable colored highlightsin output\n",
		ANSI_R("colorless"));
	printf("  %s--%-10s%s show software version\n",
		ANSI_R("version"));
    
    printf("\n");
    printf("Examples:\n");
    //line from sed --help, 79 chars, 1 character too long for good output, 78 is max limit in my cas
		   "                 add the contents of script-file to the commands to be executed";
           "123456789012345678901234567890123456789012345678901234567890123456789012345678\n";
           "  %-20s12345678901234567890123456789012345678901234567890123456\n";
           "  %-13s 56789012345678901234567890123456789012345678901234567890123456\n";
	printf("  %-13s       Start server with Device Object Instance set to what was\n", filename);
	printf("  %-13s         written in config(%d by default)\n", " ", 260001);
    printf("  %-13s 1234  Start server with Device Object Instance 1234\n", filename);
           // "The Device object-name is the text name for the device.\n"
           // "\nExample:\n");
    // printf(
        // "To simulate Device 123 named Fred, use following command:\n"
        // "%s 123 Fred\n",
        // filename);
}
static void param_version(const char *filename){
	printf("libbacnet-stack version %s, Copyright (C) 2014 by Steve Karg and others\n", BACNET_VERSION_TEXT);
}

static int parse_params(int argc, char** argv){
    const char *filename = NULL;
    filename = filename_remove_path(argv[0]);

    for (int argi = 1; argi < argc; argi++) {
        if (strcmp(argv[argi], "--help") == 0) {
            // print_usage(filename);
            param_help(filename);
			return 1;
        }
        if (strcmp(argv[argi], "--version") == 0) {
        	param_version(filename);
			return 1;
        }
        if (strcmp(argv[argi], "--colorless") == 0) {
        	ANSI::clean();
			// return 0;
        }
    }
	return 0;
}

static void Init_Service_Handlers(void)
{
    BACNET_CREATE_OBJECT_DATA object_data = { 0 };
    unsigned int i = 0;

    /* Initialize the device object and its children */
    Device_Init(NULL);
    /* create some dynamically created objects as examples */
    object_data.object_instance = BACNET_MAX_INSTANCE;
    for (i = 0; i < BACNET_OBJECT_TYPE_RESERVED_MIN; i++) {
        object_data.object_type = (BACNET_OBJECT_TYPE)i;
        object_data.error_class = ERROR_CLASS_OBJECT;
        object_data.error_code = ERROR_CODE_SUCCESS;
        if (Device_Create_Object(&object_data)) {
        	if(object_data.error_code==ERROR_CODE_SUCCESS){
	            printf(
	                "CreateObject: %d(%s-%u) %s%s%s\n",
	                i,
	                bactext_object_type_name(i),
	                (unsigned)object_data.object_instance,
	                ANSI::G,bactext_error_code_name(object_data.error_code),ANSI::U);
            }
        	else{
	            printf(
	                "CreateObject: %d(%s-%u) %s%s%s\n",
	                i,
	                bactext_object_type_name(i),
	                (unsigned)object_data.object_instance,
	                ANSI::R,bactext_error_code_name(object_data.error_code),ANSI::U);
            }
        }
    }
    /* set up our confirmed service unrecognized service handler - required! */
    apdu_set_unrecognized_service_handler_handler(handler_unrecognized_service);
    /* we need to handle who-is to support dynamic device binding */
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_WHO_IS, handler_who_is_who_am_i_unicast);
    apdu_set_unconfirmed_handler(SERVICE_UNCONFIRMED_WHO_HAS, handler_who_has);
    /* Set the handlers for any confirmed services that we support. */
    /* We must implement read property - it's required! */
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_PROPERTY, handler_read_property);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_PROP_MULTIPLE, handler_read_property_multiple);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_WRITE_PROPERTY, handler_write_property);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_WRITE_PROP_MULTIPLE, handler_write_property_multiple);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_RANGE, handler_read_range);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_REINITIALIZE_DEVICE, handler_reinitialize_device);
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_UTC_TIME_SYNCHRONIZATION, handler_timesync_utc);
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_TIME_SYNCHRONIZATION, handler_timesync);
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_YOU_ARE, handler_you_are_json_print);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_SUBSCRIBE_COV, handler_cov_subscribe);
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_COV_NOTIFICATION, handler_ucov_notification);
    /* handle communication so we can shutup when asked */
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_DEVICE_COMMUNICATION_CONTROL,
        handler_device_communication_control);
    /* handle the data coming back from private requests */
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_PRIVATE_TRANSFER,
        handler_unconfirmed_private_transfer);
    handler_unconfirmed_private_transfer_callback_set(
        handler_private_transfer_print);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_PRIVATE_TRANSFER, handler_confirmed_private_transfer);
    handler_confirmed_private_transfer_callback_set(
        handler_private_transfer_print);
    /* WriteGroup for Channels */
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_WRITE_GROUP, handler_write_group);
    /* add WriteGroup iterator to the Channel objects */
    Write_Group_Notification.callback = Channel_Write_Group;
    handler_write_group_notification_add(&Write_Group_Notification);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_CREATE_OBJECT, handler_create_object);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_DELETE_OBJECT, handler_delete_object);
    /* configure the cyclic timers */
    mstimer_set(&BACnet_Task_Timer, 1000UL);
    mstimer_set(&BACnet_TSM_Timer, 50UL);
    mstimer_set(&BACnet_Address_Timer, 60UL * 1000UL);
    mstimer_set(&BACnet_Object_Timer, 100UL);
}

int main (int argc, char** argv){

	BACNET_ADDRESS src = { 0 }; /* address where message came from */
    uint16_t pdu_len = 0;
    unsigned timeout = 1; /* milliseconds */
    uint32_t elapsed_milliseconds = 0;
    uint32_t elapsed_seconds = 0;
    BACNET_CHARACTER_STRING DeviceName;
    uint32_t device_id = 0xFFFFFFFF;
	if(parse_params(argc, argv)!=0){
		return 0;
	}
    
    if (argc > 1) {
        Device_Set_Object_Instance_Number(strtol(argv[1], NULL, 0));
    }

    printf(
        "BACnet Device ID: %u\n"
        "Max APDU: %d\n",
        Device_Object_Instance_Number(), MAX_APDU);
    /* load any static address bindings to show up in our device bindings list */
    address_init();
    Init_Service_Handlers();
    /* initialize timesync callback function. */
    handler_timesync_set_callback_set(&datetime_timesync);

    if (argc > 2) {
        Device_Object_Name_ANSI_Init(argv[2]);
    }

    if (Device_Object_Name(Device_Object_Instance_Number(), &DeviceName)) {
        printf("BACnet Device Name: %s\n", DeviceName.value);
    }
    dlenv_init();
    atexit(datalink_cleanup);
    // BACNET_PROTOCOL_REVISION=28
	#if BACNET_PROTOCOL_REVISION >= 22
	    if (Device_Object_Instance_Number() == BACNET_MAX_INSTANCE) {
	        apdu_set_unconfirmed_handler(
	            SERVICE_UNCONFIRMED_YOU_ARE, handler_you_are_device_id_set);
	        /* The Who-Am-I service is used by a sending BACnet-user
	           to indicate that it requires identity configuration
	           via the You-Are service. */
	        Send_Who_Am_I_Broadcast(
	            Device_Vendor_Identifier(), Device_Model_Name(),
	            Device_Serial_Number());
	    }
	#endif

	Config::conf_read();

    /* loop forever */
    for (;;) {
        if (device_id != Device_Object_Instance_Number()) {
            device_id = Device_Object_Instance_Number();
            if (Device_Object_Instance_Number() != BACNET_MAX_INSTANCE) {
                /* broadcast an I-Am on startup */
                Send_I_Am(&Handler_Transmit_Buffer[0]);
            }
        }
        /* input */
        pdu_len = datalink_receive(&src, &Rx_Buf[0], MAX_MPDU, timeout);

        /* process */
        if (pdu_len) {
            npdu_handler(&src, &Rx_Buf[0], pdu_len);
        }
        if (mstimer_expired(&BACnet_Task_Timer)) {
            mstimer_reset(&BACnet_Task_Timer);
            elapsed_milliseconds = mstimer_interval(&BACnet_Task_Timer);
            elapsed_seconds = elapsed_milliseconds / 1000;
            /* 1 second tasks */
            dcc_timer_seconds(elapsed_seconds);
            datalink_maintenance_timer(elapsed_seconds);
            dlenv_maintenance_timer(elapsed_seconds);
            handler_cov_timer_seconds(elapsed_seconds);
            trend_log_timer(elapsed_seconds);
        }
        if (mstimer_expired(&BACnet_TSM_Timer)) {
            mstimer_reset(&BACnet_TSM_Timer);
            elapsed_milliseconds = mstimer_interval(&BACnet_TSM_Timer);
            tsm_timer_milliseconds(elapsed_milliseconds);
        }
        if (mstimer_expired(&BACnet_Address_Timer)) {
            mstimer_reset(&BACnet_Address_Timer);
            elapsed_milliseconds = mstimer_interval(&BACnet_Address_Timer);
            elapsed_seconds = elapsed_milliseconds / 1000;
            address_cache_timer(elapsed_seconds);
        }
        handler_cov_task();
        /* output */
        if (mstimer_expired(&BACnet_Object_Timer)) {
            mstimer_reset(&BACnet_Object_Timer);
            elapsed_milliseconds = mstimer_interval(&BACnet_Object_Timer);
            Device_Timer(elapsed_milliseconds);
        }
    }

    return 0;


	    
	// std::cout << Config::bacnet_controller_addr<<std::endl;
	// std::fprintf(stderr,"%02X \n",FunctionCodes::read_coils);
	// once again - it's a tcp (>client<)
	
	// int bacnet_slave_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_UDP); //ip(7), 0


	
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
	setMbapIdentifiers(&request, Config::byteswap16(0x0001), 0x69);
	request.function_code=0x02;
	request_data->starting_addr = Config::byteswap16(0x0013);
	request_data->quantity = Config::byteswap16(0x0013);
	request.length = Config::byteswap16(sizeof(request.unit_identifier)+sizeof(pdu_maps::data_access::ReadDiscreteInputsReq));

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

