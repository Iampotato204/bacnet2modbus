#include "bacnet_device.hpp"
#include "bacnet_analog_input.hpp"

#include "bacnet/basic/object/device.h"
#include "bacnet/basic/sys/keylist.h"
#include "bacnet/bactext.h"

#include "../translator_helper_lib.hpp"
/* analog output
static const int32_t _Properties_Required[] = {
    PROP_CURRENT_COMMAND_PRIORITY,
    PROP_EVENT_STATE,
    PROP_OBJECT_IDENTIFIER,
    PROP_OBJECT_NAME,
    PROP_OBJECT_TYPE,
    PROP_OUT_OF_SERVICE,
    PROP_PRESENT_VALUE,
    PROP_PRIORITY_ARRAY,
    PROP_RELINQUISH_DEFAULT,
    PROP_STATUS_FLAGS,
    PROP_UNITS,
    -1
};

static const int32_t _Properties_Optional[] = {
    PROP_COV_INCREMENT,
    PROP_DESCRIPTION,
    PROP_MAX_PRES_VALUE,
    PROP_MIN_PRES_VALUE,
    PROP_RELIABILITY,
    -1
};

static const int32_t _Properties_Proprietary[] = {
    -1
};

static const int32_t _Writable_Properties[] = {
    PROP_COV_INCREMENT,
    PROP_DESCRIPTION,
    PROP_MAX_PRES_VALUE,
    PROP_MIN_PRES_VALUE,
    PROP_OBJECT_NAME,
    PROP_OUT_OF_SERVICE,
    PROP_PRESENT_VALUE,
    PROP_UNITS,
    -1
};
*/

//static OS_Keylist Object_Lists[MAX_NUM_DEVICES];
//#define Object_List (Object_Lists[Routed_Device_Object_Index()])

static const int32_t Properties_Required[] = {
    PROP_EVENT_STATE,
    PROP_OBJECT_IDENTIFIER,
    PROP_OBJECT_NAME,
    PROP_OBJECT_TYPE,
    PROP_OUT_OF_SERVICE,
    PROP_PRESENT_VALUE,
    PROP_STATUS_FLAGS,
    PROP_UNITS,
    -1
};

static const int32_t Properties_Optional[] = {
    PROP_COV_INCREMENT,
    PROP_DESCRIPTION,
    PROP_MAX_PRES_VALUE,
    PROP_MIN_PRES_VALUE,
    PROP_RELIABILITY,
    -1
};

static const int32_t Properties_Proprietary[] = {
    -1
};

static const int32_t Writable_Properties[] = {
    PROP_COV_INCREMENT,
    PROP_DESCRIPTION,
    PROP_OBJECT_NAME,
    PROP_OUT_OF_SERVICE,
    PROP_UNITS,
    -1
};

/*
std::map<BACnetPropertyIdentifier, char*> CustomObjects::Device::propMapCharstringPointers{
    {PROP_APPLICATION_SOFTWARE_VERSION, CustomObjects::Device::applicationSoftwareVersion},
    {PROP_DESCRIPTION, CustomObjects::Device::description},
    {PROP_FIRMWARE_REVISION, CustomObjects::Device::firmwareRevision},
    {PROP_LOCATION, CustomObjects::Device::location},
    {PROP_MODEL_NAME, CustomObjects::Device::modelName},
//    {PROP_OBJECT_NAME, CustomObjects::Device::deviceNameCstr},
    {PROP_SERIAL_NUMBER, CustomObjects::Device::serialNumber},
    {PROP_VENDOR_NAME, CustomObjects::Device::vendorName}
};
std::map<BACnetPropertyIdentifier, std::function<uint64_t()>> CustomObjects::Device::propMapUint64{
    {PROP_APDU_TIMEOUT, apdu_timeout},
    {PROP_DATABASE_REVISION, Device_Database_Revision},
    {PROP_MAX_APDU_LENGTH_ACCEPTED, CustomObjects::Device::getMaxApduAccepted},
    {PROP_NUMBER_OF_APDU_RETRIES, apdu_retries},
    {PROP_PROTOCOL_REVISION, Device_Protocol_Revision},
    {PROP_PROTOCOL_VERSION, Device_Protocol_Version},
    {PROP_VENDOR_IDENTIFIER, CustomObjects::Device::getVendorIdentifier}
};
*/
int CustomObjects::AnalogInput::read_property(BACnet_Read_Property_Data *rpdata){
//    return Analog_Input_Read_Property(rpdata);
    int apdu_len = 0; /* return value */
    float realValue=4.20f;

//    struct object_functions *pObject = NULL;
    struct analog_input_descr *pObject = NULL;
//    uint16_t apdu_max = 0;

    if ((rpdata == NULL) ||
            (rpdata->application_data == NULL) ||
            (rpdata->application_data_len == 0)) {
        return 0;
    }
//    if (!pObject) {return BACNET_STATUS_ERROR;}
//    apdu_max = rpdata->application_data_len;

    std::fprintf(stderr,"Analog Input read_property %d(%s)\n", rpdata->object_property, bactext_property_name(rpdata->object_property));
    switch (rpdata->object_property) {
        case PROP_PRESENT_VALUE:
//            call MODBUS device
//            real_value = Analog_Input_Present_Value(rpdata->object_instance);
            std::fprintf(stderr,"Connecting to MODBUS device\n");
            apdu_len = encode_application_real(rpdata->application_data, realValue);
            break;

        default:
            apdu_len = Analog_Input_Read_Property(rpdata);
            break;
    }

    return apdu_len;
}
