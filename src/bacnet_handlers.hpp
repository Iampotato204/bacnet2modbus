#ifndef BACNET_HANDLERS_HPP
#define BACNET_HANDLERS_HPP

//#include <stddef.h>
//#include <stdint.h>
//#include <stdbool.h>
//#include <stdint.h>
#include <cstring>
#include <iostream>
//#include <stdio.h>

//#include "bacnet/npdu.h"

#include "bacnet/abort.h"
#include "bacnet/apdu.h"
#include "bacnet/bacdef.h"
#include "bacnet/bacerror.h"
#include "bacnet/bacdcode.h"
#include "bacnet/bactext.h"
#include "bacnet/memcopy.h"
#include "bacnet/npdu.h"
#include "bacnet/proplist.h" //struct special_property_list_t
#include "bacnet/reject.h"
//#include "bacnet/rpm.h"
#include "bacnet/basic/object/device.h"
#include "bacnet/basic/object/netport.h"
#include "bacnet/basic/service/h_apdu.h"
#include "bacnet/basic/services.h"
#include "bacnet/basic/sys/debug.h"
#include "bacnet/basic/tsm/tsm.h"
#include "bacnet/datalink/datalink.h"
//redefine stupid library global declaration
#define debug_print printf
#define debug_print_ok(txt) printf("%s%s%s", ANSI_LG(txt));fflush(stdout)
#include "modbus_mapping.hpp"
#include "translator_helper_lib.hpp"

namespace bacnet_handlers{
    void hexlog(void* buf, int len);
    void register_handler(BACNET_CONFIRMED_SERVICE service_choice, confirmed_function pFunction);

    BACNET_PROPERTY_ID RPM_Object_Property(
        struct special_property_list_t *pPropertyList,
        BACNET_PROPERTY_ID special_property,
        unsigned index);
    unsigned int RPM_Object_Property_Count(
        struct special_property_list_t *pPropertyList,
        BACNET_PROPERTY_ID special_property);
    int RPM_Encode_Property(
        uint8_t *apdu,
        uint16_t offset,
        uint16_t max_apdu,
        BACNET_RPM_DATA *rpmdata,
        uint8_t* Temp_Buf);

    void read_property(
        uint8_t *service_request,
        uint16_t service_len,
        BACNET_ADDRESS *src,
        BACNET_CONFIRMED_SERVICE_DATA *service_data);
    void read_property_multiple(
        uint8_t *service_request,
        uint16_t service_len,
        BACNET_ADDRESS *src,
        BACNET_CONFIRMED_SERVICE_DATA *service_data);
}
#endif //BACNET_HANDLERS_HPP
