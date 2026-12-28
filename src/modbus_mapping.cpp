#include "modbus_mapping.hpp"
#include "translator_helper_lib.hpp"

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
