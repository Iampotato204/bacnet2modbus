#include "bacnet_device.hpp"
#include "bacnet_analog_input.hpp"

#include "bacnet/basic/object/device.h"
#include "bacnet/bactext.h"

#include "../translator_helper_lib.hpp"

//std::vector<BACnet_Create_Object_Data> CustomObjects::object_list={};

// custom defined because library implentation list is hidden from global scope and realizes several test devices that we do not need
object_functions CustomObjects::objectList[] = {
{ OBJECT_DEVICE,
    NULL /* Init - don't init Device or it will recourse! */,
    Device_Count,
    Device_Index_To_Instance,
    Device_Valid_Object_Instance_Number,
    Device_Object_Name,
    CustomObjects::Device::read_property,
    Device_Write_Property_Local,
    Device_Property_Lists,
    DeviceGetRRInfo,
    NULL /* Iterator */,
    NULL /* Value_Lists */,
    NULL /* COV */,
    NULL /* COV Clear */,
    NULL /* Intrinsic Reporting */,
    NULL /* Add_List_Element */,
    NULL /* Remove_List_Element */,
    NULL /* Create */,
    NULL /* Delete */,
    NULL /* Timer */,
    Device_Writable_Property_List},
{ OBJECT_NETWORK_PORT,
    Network_Port_Init,
    Network_Port_Count,
    Network_Port_Index_To_Instance,
    Network_Port_Valid_Instance,
    Network_Port_Object_Name,
    Network_Port_Read_Property,
    Network_Port_Write_Property,
    Network_Port_Property_Lists,
    NULL /* ReadRangeInfo */,
    NULL /* Iterator */,
    NULL /* Value_Lists */,
    NULL /* COV */,
    NULL /* COV Clear */,
    NULL /* Intrinsic Reporting */,
    NULL /* Add_List_Element */,
    NULL /* Remove_List_Element */,
    NULL /* Create */,
    NULL /* Delete */,
    NULL /* Timer */,
    Network_Port_Writable_Property_List },
{ OBJECT_ANALOG_INPUT,
    Analog_Input_Init,
    Analog_Input_Count,
    Analog_Input_Index_To_Instance,
    Analog_Input_Valid_Instance,
    Analog_Input_Object_Name,
    CustomObjects::AnalogInput::read_property,
    Analog_Input_Write_Property,
    Analog_Input_Property_Lists,
    NULL /* ReadRangeInfo */,
    NULL /* Iterator */,
    Analog_Input_Encode_Value_List,
    Analog_Input_Change_Of_Value,
    Analog_Input_Change_Of_Value_Clear,
    Analog_Input_Intrinsic_Reporting,
    NULL /* Add_List_Element */,
    NULL /* Remove_List_Element */,
    Analog_Input_Create,
    Analog_Input_Delete,
    NULL /* Timer */,
    Analog_Input_Writable_Property_List },    
{ OBJECT_ANALOG_OUTPUT,
      Analog_Output_Init,
      Analog_Output_Count,
      Analog_Output_Index_To_Instance,
      Analog_Output_Valid_Instance,
      Analog_Output_Object_Name,
      Analog_Output_Read_Property,
      Analog_Output_Write_Property,
      Analog_Output_Property_Lists,
      NULL /* ReadRangeInfo */,
      NULL /* Iterator */,
      Analog_Output_Encode_Value_List,
      Analog_Output_Change_Of_Value,
      Analog_Output_Change_Of_Value_Clear,
      NULL /* Intrinsic Reporting */,
      NULL /* Add_List_Element */,
      NULL /* Remove_List_Element */,
      Analog_Output_Create,
      Analog_Output_Delete,
      NULL /* Timer */,
      Analog_Output_Writable_Property_List },
{ MAX_BACNET_OBJECT_TYPE, // terminator
    NULL,NULL,NULL,NULL,NULL,
    NULL,NULL,NULL,NULL,NULL,
    NULL,NULL,NULL,NULL,NULL,
    NULL,NULL,NULL,NULL,NULL}
};

int CustomObjects::declare_default_objects(){
    BACnet_Create_Object_Data defaultData[]={
    //        {.object_instance=root, .object_type=OBJECT_ANALOG_INPUT, .error_class=ERROR_CLASS_OBJECT, .error_code = ERROR_CODE_SUCCESS}
        {.object_type=OBJECT_ANALOG_INPUT},
        {.object_type=OBJECT_ANALOG_INPUT},
        {.object_type=OBJECT_ANALOG_INPUT},
        {.object_type=OBJECT_ANALOG_OUTPUT},
        {.object_type=OBJECT_ANALOG_VALUE}
    //        {.object_type=BACNET_OBJECT_TYPE(MAX_BACNET_OBJECT_TYPE+1)}
    //        BACNET_OBJECT_TYPE
    };
    return CustomObjects::declare_objects(defaultData, (sizeof defaultData)/(sizeof defaultData[0]));
}

int CustomObjects::declare_objects(BACnet_Create_Object_Data *objArray, int len){
    int object_count=0;
//    object_list.clear();
//    object_list.push_back(BACnet_Create_Object_Data());


//    uint32_t object_instance;
//    BACNET_OBJECT_TYPE object_type;
//    BACNET_ERROR_CLASS error_class;
//    BACNET_ERROR_CODE error_code;
//#if BACNET_CREATE_OBJECT_LIST_VALUES_ENABLED
//    /* list of values similar to WriteProperty - decoded later */
//    uint8_t application_data[MAX_APDU];
//#endif
//    int application_data_len;

    unsigned int instance_counter[BACNET_OBJECT_TYPE_RESERVED_MIN]={};
    for (int type = 0; type < BACNET_OBJECT_TYPE_RESERVED_MIN; type++) {
        instance_counter[type]=0;
    }
    if(objArray==NULL){
        return 0;
    }

    BACnet_Create_Object_Data tmp_object={0};
    for (int i = 0; i < len; i++) {
//        tmp_object = default_data[i];
//        printf("%d\n",i);
//        tmp_object.object_instance = default_data[i].object_instance;
        tmp_object.object_instance = instance_counter[objArray[i].object_type];
        tmp_object.object_type = objArray[i].object_type;
        tmp_object.error_class = ERROR_CLASS_OBJECT;
        tmp_object.error_code = ERROR_CODE_SUCCESS;
        if (Device_Create_Object(&tmp_object)) {
            if(tmp_object.error_code==ERROR_CODE_SUCCESS){
                object_count++;
                printf(
                    "CreateObject: %d(%s-%u) %s%s%s\n",
                    i,
                    bactext_object_type_name(tmp_object.object_type),
                    (unsigned)tmp_object.object_instance,
                    ANSI_G(bactext_error_code_name(tmp_object.error_code)));
            }
            else{
                printf(
                    "CreateObject failed: %d(%s-%u) %s%s%s\n",
                    i,
                    bactext_object_type_name(tmp_object.object_type),
                    (unsigned)tmp_object.object_instance,
                    ANSI_R(bactext_error_code_name(tmp_object.error_code)));
            }
        }
        instance_counter[objArray[i].object_type]++;
    }
    return object_count;
}

void CustomObjects::device_init(){
    Device_Init(CustomObjects::objectList);
}

static const int32_t _Device_Properties_Required[] = {
    /* List of Required properties in this object */
    PROP_APDU_TIMEOUT,
    PROP_APPLICATION_SOFTWARE_VERSION,
    PROP_DATABASE_REVISION,
    PROP_DEVICE_ADDRESS_BINDING,
    PROP_FIRMWARE_REVISION,
    PROP_MAX_APDU_LENGTH_ACCEPTED,
    PROP_MODEL_NAME,
    PROP_NUMBER_OF_APDU_RETRIES,
    PROP_OBJECT_IDENTIFIER,
    PROP_OBJECT_LIST,
    PROP_OBJECT_NAME,
    PROP_OBJECT_TYPE,
    PROP_PROTOCOL_OBJECT_TYPES_SUPPORTED,
    PROP_PROTOCOL_REVISION,
    PROP_PROTOCOL_SERVICES_SUPPORTED,
    PROP_PROTOCOL_VERSION,
    PROP_SEGMENTATION_SUPPORTED,
    PROP_SYSTEM_STATUS,
    PROP_VENDOR_IDENTIFIER,
    PROP_VENDOR_NAME,
    -1
};

static const int32_t _Device_Properties_Optional[] = {
/* List of Optional properties in this object */
    PROP_ACTIVE_COV_SUBSCRIPTIONS,
    PROP_DAYLIGHT_SAVINGS_STATUS,
    PROP_DESCRIPTION,
    PROP_LAST_RESTART_REASON,
    PROP_LOCAL_DATE,
    PROP_LOCAL_TIME,
    PROP_LOCATION,
    PROP_SERIAL_NUMBER,
    PROP_TIME_OF_DEVICE_RESTART,
    PROP_UTC_OFFSET,
    -1
};

static const int32_t _Device_Properties_Proprietary[] = {
    /* List of Proprietary properties in this object */
    -1
};


uint32_t CustomObjects::Device::objectInstanceNumber = 260001;
BACnet_Character_String CustomObjects::Device::deviceName;
BACnetDeviceStatus CustomObjects::Device::systemStatus = STATUS_OPERATIONAL;
uint16_t CustomObjects::Device::vendorIdentifier = BACNET_VENDOR_ID;
char CustomObjects::Device::applicationSoftwareVersion[MAX_DEV_VER_LEN + 1] = "1.0";
char CustomObjects::Device::description[MAX_DEV_DESC_LEN + 1] = "server";
char CustomObjects::Device::firmwareRevision[MAX_DEV_VER_LEN + 1];// = BACNET_VERSION_TEXT;
char CustomObjects::Device::location[MAX_DEV_LOC_LEN + 1] = "USA";
char CustomObjects::Device::modelName[MAX_DEV_MOD_LEN + 1] = "GNU";
char CustomObjects::Device::serialNumber[MAX_DEV_DESC_LEN + 1] = "BACnetDMcN56RBkeDJuNfxn3M44tfC2Y";
char CustomObjects::Device::vendorName[33];
uint8_t CustomObjects::Device::deviceUUID[16];
BACnetSegmentation CustomObjects::Device::segmentation_supported=SEGMENTATION_NONE; // SEGMENTATION_BOTH

uint64_t CustomObjects::Device::getMaxApduAccepted(){
    return MAX_APDU;
};
uint64_t CustomObjects::Device::getVendorIdentifier(){
    return CustomObjects::Device::vendorIdentifier;
};
uint32_t CustomObjects::Device::getUtcOffset(){
    return Device_UTC_Offset();
};
void CustomObjects::Device::updateTime(){
    Device_UTC_Offset();
};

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

int CustomObjects::Device::read_property(BACnet_Read_Property_Data *rpdata){
    int apdu_len = 0; /* return value */
    BACNET_BIT_STRING bit_string = { 0 };
    BACNET_CHARACTER_STRING char_string = { 0 };
    uint32_t i = 0;
    uint32_t count = 0;
    uint8_t *apdu = NULL;
    struct object_functions *pObject = NULL;
    uint16_t apdu_max = 0;

    if ((rpdata == NULL) || (rpdata->application_data == NULL) ||
        (rpdata->application_data_len == 0)) {
        return 0;
    }
//    Device_Read_Property_Local(rpdata);
    apdu = rpdata->application_data;
    apdu_max = rpdata->application_data_len;
    switch (rpdata->object_property) {
        case PROP_APDU_TIMEOUT:
        case PROP_DATABASE_REVISION:
        case PROP_MAX_APDU_LENGTH_ACCEPTED:
        case PROP_NUMBER_OF_APDU_RETRIES:
        case PROP_PROTOCOL_REVISION:
        case PROP_PROTOCOL_VERSION:
        case PROP_VENDOR_IDENTIFIER:
            apdu_len = encode_application_unsigned(
                &apdu[0],
                CustomObjects::Device::propMapUint64[rpdata->object_property]());
            break;

        case PROP_DEVICE_ADDRESS_BINDING:
            apdu_len = address_list_encode(&apdu[0], apdu_max);
            if (apdu_len < 0) {
                rpdata->error_code =
                    ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                apdu_len = BACNET_STATUS_ABORT;
            }
            break;


        case PROP_OBJECT_IDENTIFIER:
            apdu_len = encode_application_object_id(
                &apdu[0], OBJECT_DEVICE, CustomObjects::Device::objectInstanceNumber);
            break;
        case PROP_OBJECT_LIST:
            count = Device_Object_List_Count();
            apdu_len = bacnet_array_encode(
                rpdata->object_instance, rpdata->array_index,
                Device_Object_List_Element_Encode, count, apdu, apdu_max);
            if (apdu_len == BACNET_STATUS_ABORT) {
                if(CustomObjects::Device::segmentation_supported){
                    rpdata->error_code = ERROR_CODE_ABORT_BUFFER_OVERFLOW;
                } else{
                    rpdata->error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                }
            } else if (apdu_len == BACNET_STATUS_ERROR) {
                rpdata->error_class = ERROR_CLASS_PROPERTY;
                rpdata->error_code = ERROR_CODE_INVALID_ARRAY_INDEX;
            }
            break;
        case PROP_OBJECT_TYPE:
            apdu_len = encode_application_enumerated(&apdu[0], OBJECT_DEVICE);
            break;
        case PROP_SYSTEM_STATUS:
            apdu_len = encode_application_enumerated(&apdu[0],
                    CustomObjects::Device::systemStatus);
            break;
        case PROP_SEGMENTATION_SUPPORTED:
            apdu_len = encode_application_enumerated(&apdu[0],
                    CustomObjects::Device::segmentation_supported);
            break;
        case PROP_PROTOCOL_SERVICES_SUPPORTED:
            /* Note: list of services that are executed, not initiated. */
            bitstring_init(&bit_string);
            for (i = 0; i < MAX_BACNET_SERVICES_SUPPORTED; i++) {
                /* automatic lookup based on handlers set */
                bitstring_set_bit(
                    &bit_string, (uint8_t)i,
                    apdu_service_supported((BACNET_SERVICES_SUPPORTED)i));
            }
            apdu_len = encode_application_bitstring(&apdu[0], &bit_string);
            break;

        case PROP_PROTOCOL_OBJECT_TYPES_SUPPORTED:
            /* Note: this is the list of objects that can be in this device,
               not a list of objects that this device can access */
            bitstring_init(&bit_string);
            for (i = 0; i < MAX_ASHRAE_OBJECT_TYPE; i++) {
                /* initialize all the object types to not-supported */
                bitstring_set_bit(&bit_string, (uint8_t)i, false);
            }
            /* set the object types with objects to supported */

            pObject = CustomObjects::objectList;
            while (pObject->Object_Type < MAX_BACNET_OBJECT_TYPE) {
                if ((pObject->Object_Count) && (pObject->Object_Count() > 0)) {
                    bitstring_set_bit(
                        &bit_string, (uint8_t)pObject->Object_Type, true);
                }
                pObject++;
            }
            apdu_len = encode_application_bitstring(&apdu[0], &bit_string);
            break;


        case PROP_APPLICATION_SOFTWARE_VERSION:
        case PROP_DESCRIPTION: //optional
        case PROP_FIRMWARE_REVISION:
        case PROP_LOCATION: //optional
        case PROP_MODEL_NAME:
        case PROP_SERIAL_NUMBER: //optional
        case PROP_VENDOR_NAME:
            characterstring_init_ansi(&char_string,
                    CustomObjects::Device::propMapCharstringPointers[rpdata->object_property]);
            apdu_len = encode_application_character_string(&apdu[0],
                    &char_string);
            break;
        case PROP_OBJECT_NAME:
            apdu_len = encode_application_character_string(&apdu[0],
                    &(CustomObjects::Device::deviceName));
            break;


//        All optional
        case PROP_ACTIVE_COV_SUBSCRIPTIONS:
            apdu_len = handler_cov_encode_subscriptions(&apdu[0], apdu_max);
            if (apdu_len < 0) {
                rpdata->error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                apdu_len = BACNET_STATUS_ABORT;
            }
            break;
        case PROP_DAYLIGHT_SAVINGS_STATUS:
            CustomObjects::Device::updateTime();
            apdu_len = encode_application_boolean(&apdu[0], Device_Daylight_Savings_Status());
            break;
        case PROP_LAST_RESTART_REASON:
            apdu_len = encode_application_enumerated(&apdu[0], Device_Last_Restart_Reason());
            break;

        // technically, only needed for PROP_LOCAL_DATE and PROP_LOCAL_TIME, buh oh well
        BACnet_DateTime tmpDateTime;
        Device_getCurrentDateTime(&tmpDateTime); // also calls Update_Current_Time
        case PROP_LOCAL_DATE:
            apdu_len = encode_application_date(&apdu[0], &(tmpDateTime.date));
            break;
        case PROP_LOCAL_TIME:
            apdu_len = encode_application_date(&apdu[0], &(tmpDateTime.date));
            break;
        case PROP_TIME_OF_DEVICE_RESTART:
            BACnet_Timestamp tmpTimeOfRestart;
            Device_Time_Of_Restart(&tmpTimeOfRestart);
            apdu_len = bacapp_encode_timestamp(&apdu[0], &tmpTimeOfRestart);
            break;
        case PROP_UTC_OFFSET:
//            CustomObjects::Device::updateTime(); //auto
            apdu_len = encode_application_signed(&apdu[0], CustomObjects::Device::getUtcOffset());
            break;


        default:
            rpdata->error_class = ERROR_CLASS_PROPERTY;
            rpdata->error_code = ERROR_CODE_UNKNOWN_PROPERTY;
            apdu_len = BACNET_STATUS_ERROR;

            std::fprintf(stderr,"Can't handle property %d(%s)\n", rpdata->object_property, bactext_property_name(rpdata->object_property));
            break;
    }

    return apdu_len;
}
