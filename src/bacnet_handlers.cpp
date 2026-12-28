#include "bacnet_handlers.hpp"
#include "modbus_mapping.hpp"

void bacnet_handlers::hexlog(void* buf, int len){
    for (int i=0; i<len; i+=16){
        for (int k=i; k<i+16; k++){
            if(k<len)
                std::fprintf(stderr,"%02X ",((uint8_t*)buf)[k]);
            else
                std::fprintf(stderr,"   ");
            if ((k+1)%8==0)
                std::fprintf(stderr,"_ ");
        }
        if(true)
        for (int k=i; k<i+16; k++){
            if(k<len)
                if(((uint8_t*)(buf))[k]>31){
                    std::fprintf(stderr,"%.1s",&((char*)buf)[k]);
                } else{
                    std::fprintf(stderr, "%s%s%s", ANSI_R("."));
                }
            else
                std::fprintf(stderr," ");
        }
        std::fprintf(stderr,"\n");
    }

    std::fprintf(stderr,"\n");
}
void bacnet_handlers::register_handler(
    BACNET_CONFIRMED_SERVICE service_choice,
    confirmed_function pFunction)
{
//    bactext_confirmed_service_name_default
//    debug_print("property %d(%s) requested\n", service_choice, bactext_property_name(service_choice));
    debug_print("service %d(%s) registered\n", service_choice, bactext_confirmed_service_name_default(service_choice,"unknown"));
    apdu_set_confirmed_handler(service_choice, pFunction);
}

BACNET_PROPERTY_ID bacnet_handlers::RPM_Object_Property(
    struct special_property_list_t *pPropertyList,
    BACNET_PROPERTY_ID special_property,
    unsigned index)
{
    int property = -1; /* return value */
    unsigned int required, optional, proprietary;

    required = pPropertyList->Required.count;
    optional = pPropertyList->Optional.count;
    proprietary = pPropertyList->Proprietary.count;
    if (special_property == PROP_ALL) {
        if (index < required) {
            property = pPropertyList->Required.pList[index];
        } else if (index < (required + optional)) {
            index -= required;
            property = pPropertyList->Optional.pList[index];
        } else if (index < (required + optional + proprietary)) {
            index -= (required + optional);
            property = pPropertyList->Proprietary.pList[index];
        }
    } else if (special_property == PROP_REQUIRED) {
        if (index < required) {
            property = pPropertyList->Required.pList[index];
        }
    } else if (special_property == PROP_OPTIONAL) {
        if (index < optional) {
            property = pPropertyList->Optional.pList[index];
        }
    }

    return (BACNET_PROPERTY_ID)property;
}

unsigned int bacnet_handlers::RPM_Object_Property_Count(
    struct special_property_list_t *pPropertyList,
    BACNET_PROPERTY_ID special_property)
{
    unsigned count = 0; /* return value */

    if (special_property == PROP_ALL) {
        count = pPropertyList->Required.count + pPropertyList->Optional.count +
            pPropertyList->Proprietary.count;
    } else if (special_property == PROP_REQUIRED) {
        count = pPropertyList->Required.count;
    } else if (special_property == PROP_OPTIONAL) {
        count = pPropertyList->Optional.count;
    }

    return count;
}

int bacnet_handlers::RPM_Encode_Property(
    uint8_t *apdu,
    uint16_t offset,
    uint16_t max_apdu,
    BACNET_RPM_DATA *rpmdata,
    uint8_t* Temp_Buf)
{
    int len = 0;
    size_t copy_len = 0;
    int apdu_len = 0;
    BACNET_READ_PROPERTY_DATA rpdata;
    debug_print("obj_property %d\n",rpmdata->object_property);

    len = rpm_ack_encode_apdu_object_property(
        &Temp_Buf[0], rpmdata->object_property, rpmdata->array_index);
//    debug_print("rpm_encode len(1)%d\n", len);
    copy_len = memcopy(&apdu[0], &Temp_Buf[0], offset, len, max_apdu);
    if (copy_len == 0) {
        debug_print("error copying temp buf to apdu\n");
        rpmdata->error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
        return BACNET_STATUS_ABORT;
    }
    apdu_len += len;
    rpdata.error_class = ERROR_CLASS_OBJECT;
    rpdata.error_code = ERROR_CODE_UNKNOWN_OBJECT;
    rpdata.object_type = rpmdata->object_type;
    rpdata.object_instance = rpmdata->object_instance;
    rpdata.object_property = rpmdata->object_property;
    rpdata.array_index = rpmdata->array_index;
    rpdata.application_data = &Temp_Buf[0];
    rpdata.application_data_len = sizeof(Temp_Buf);

    if ((rpmdata->object_property == PROP_ALL) ||
        (rpmdata->object_property == PROP_REQUIRED) ||
        (rpmdata->object_property == PROP_OPTIONAL)) {
        /* special properties only get ERROR encoding */
        len = BACNET_STATUS_ERROR;
    } else if (!read_property_bacnet_array_valid(&rpdata)) {
        len = BACNET_STATUS_ERROR;
    } else {
        len = Device_Read_Property(&rpdata);
        if(len<0){
            debug_print("Couldn`t read object property: %d; maybe object doesnt define it\n",rpmdata->object_property);
            debug_print("For whatever resaon, this does not happen when using same callback, but defined in library.");
        }
    }

//    debug_print("rpm_encode len(2)%d\n", len);
    if (len < 0) {
        if ((len == BACNET_STATUS_ABORT) || (len == BACNET_STATUS_REJECT)) {
            rpmdata->error_code = rpdata.error_code;
            /* pass along aborts and rejects for now */
            return len; /* Ie, Abort */
        }
        /* error was returned - encode that for the response */
        len = rpm_ack_encode_apdu_object_property_error(
            &Temp_Buf[0], rpdata.error_class, rpdata.error_code);
        copy_len =
            memcopy(&apdu[0], &Temp_Buf[0], offset + apdu_len, len, max_apdu);

        if (copy_len == 0) {
            rpmdata->error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
            return BACNET_STATUS_ABORT;
        }
    } else if ((offset + apdu_len + 1 + len + 1) < max_apdu) {
        /* enough room to fit the property value and tags */
        len = rpm_ack_encode_apdu_object_property_value(
            &apdu[offset + apdu_len], &Temp_Buf[0], len);
    } else {
        /* not enough room - abort! */
        rpmdata->error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
        return BACNET_STATUS_ABORT;
    }
    apdu_len += len;

    return apdu_len;
}
