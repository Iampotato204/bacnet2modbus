#include "../bacnet_handlers.hpp"
#define BACNET_NOERR 1

void bacnet_handlers::read_property(
    uint8_t *service_request,
    uint16_t service_len,
    BACNET_ADDRESS *requester_addr,
    BACNET_CONFIRMED_SERVICE_DATA *service_data)
{
    BACNET_READ_PROPERTY_DATA rpdata;
    int len = 0;
    int pdu_len = 0;
    int npdu_len = 0;
    int apdu_begin_len = 0;
    int apdu_len = 0;
    int ack_end_len = 0;
    BACNET_NPDU_DATA npdu_data;
//    bool berror = true; /* assume that there is an error */
    int bacerror = BACNET_NOERR; //0 is error code
    int bytes_sent = 0;
    uint8_t pdu_buffer[MAX_PDU];
    // pointer is kept for next function calls, so buffer is not zeroed
    std::memset(pdu_buffer,0,MAX_PDU);

    BACNET_ADDRESS my_address;
    datalink_get_my_address(&my_address);

    /* configure default error code as an abort since it is common */
    rpdata.error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
    /* encode the NPDU portion of the packet */
    npdu_encode_npdu_data(&npdu_data, false, (BACNET_MESSAGE_PRIORITY)(service_data->priority));
    npdu_len = npdu_encode_pdu(
        &pdu_buffer[0], requester_addr, &my_address, &npdu_data);
    if (npdu_len <= 0) {
        /* If 0 or negative, there were problems with the data or encoding. */
        bacerror = BACNET_STATUS_ABORT;
        debug_print("RP: npdu_encode_pdu error.\n");
    } else if (service_len == 0) {
        bacerror = BACNET_STATUS_REJECT;
        rpdata.error_code = ERROR_CODE_REJECT_MISSING_REQUIRED_PARAMETER;
        debug_print("RP: Missing Required Parameter.\n");
    } else if (service_data->segmented_message) {
        /* we don't support segmentation - send an abort */
        bacerror = BACNET_STATUS_ABORT;
        debug_print("RP: Segmented message.\n");
    } else {
        len = rp_decode_service_request(service_request, service_len, &rpdata);
        if (len <= 0) {
            debug_print("RP: Unable to decode Request!\n");
        } else {
            /* When the object-type in the Object Identifier parameter
               contains the value DEVICE and the instance in the 'Object
               Identifier' parameter contains the value 4194303, the responding
               BACnet-user shall treat the Object Identifier as if it correctly
               matched the local Device object. This allows the device instance
               of a device that does not generate I-Am messages to be
               determined. */
            if ((rpdata.object_type == OBJECT_DEVICE) &&
                (rpdata.object_instance == BACNET_MAX_INSTANCE)) {
                rpdata.object_instance = Device_Object_Instance_Number();
            }
            /* When the object-type in the Object Identifier parameter
               contains the value NETWORK_PORT and the instance in the 'Object
               Identifier' parameter contains the value 4194303, the responding
               BACnet-user shall treat the Object Identifier as if it correctly
               matched the local Network Port object representing the network
               port through which the request was received. This allows the
               network port instance of the network port that was used to
               receive the request to be determined. */
            if ((rpdata.object_type == OBJECT_NETWORK_PORT) &&
                (rpdata.object_instance == BACNET_MAX_INSTANCE)) {
                rpdata.object_instance = Network_Port_Index_To_Instance(0);
            }

            apdu_begin_len = rp_ack_encode_apdu_init(
                &pdu_buffer[npdu_len],
                service_data->invoke_id,
                &rpdata); //zero on error
            /* configure our storage */
            ack_end_len = rp_ack_encode_apdu_object_property_end(NULL);
            //pointer to beginning of buffer for writing application data
            rpdata.application_data = &pdu_buffer[npdu_len + apdu_begin_len];
            //max data len available
            rpdata.application_data_len = sizeof(pdu_buffer) -
                (npdu_len + apdu_begin_len + ack_end_len);

            if (read_property_bacnet_array_valid(&rpdata)) {
                apdu_len = Device_Read_Property(&rpdata); //zero if no data
            } else {
                debug_print("RP: Data invalid!\n");
                bacerror = BACNET_STATUS_ERROR;
            }
//            apdu_len = apdu_begin_len;

            if (apdu_len == 0) {
                debug_print("RP: No data!\n");
            } else if (apdu_len > 0) {
//                apdu_len += len;
                ack_end_len = rp_ack_encode_apdu_object_property_end(
                    &pdu_buffer[npdu_len + apdu_begin_len + apdu_len]);
//                debug_print("RP: Ack end len:%d\n", ack_end_len); //1
                apdu_len += apdu_begin_len;
                apdu_len += ack_end_len;
                //surprized it doesnt take npdu in account
                if (apdu_len > service_data->max_resp) {
                    /* too big for the sender - send an abort!
                       Setting of error code needed here as read property
                       processing may have overridden the default set at start
                     */
                    rpdata.error_code =
                        ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                    debug_print("RP: Message too large.\n");
                    bacerror = BACNET_STATUS_ABORT;
                } else {
                    debug_print_ok("RP: Sending Ack!\n");
//                    debug_print("a");fflush(stdout);
                    bacerror = BACNET_NOERR;
                }
            } else {
                bacerror = len;
            }
        }
    }
    switch (bacerror){
        case BACNET_STATUS_ABORT:
            debug_print("RP: Sending Abort!\n");
            apdu_len = abort_encode_apdu(
                &pdu_buffer[npdu_len], service_data->invoke_id,
                abort_convert_error_code(rpdata.error_code), true);
            break;
        case BACNET_STATUS_ERROR:
            debug_print("RP: Sending Error!\n");
            apdu_len = bacerror_encode_apdu(
                &pdu_buffer[npdu_len], service_data->invoke_id,
                SERVICE_CONFIRMED_READ_PROPERTY, rpdata.error_class,
                rpdata.error_code);
            break;
        case BACNET_STATUS_REJECT:
            debug_print("RP: Sending Reject!\n");
            apdu_len = reject_encode_apdu(
                &pdu_buffer[npdu_len], service_data->invoke_id,
                reject_convert_error_code(rpdata.error_code));
            break;
    }
//    debug_print("property %d(%s) requested\n", rpdata.object_type, bactext_property_name(rpdata.object_type));

    pdu_len = apdu_len + npdu_len;
    // sends 4 bytes of BVLC (check bvlc_encode_original_unicast)
    // + NPDU
    // + APDU (apdu_begin_len + apdu_len + ack_end_len)
    bytes_sent = bvlc_send_pdu(
        requester_addr, &npdu_data, &pdu_buffer[0], pdu_len);
    //have to be careful, this is not always the case
    int bvlc_len=4;
    if(Config::enableApduDump)
        hexlog(pdu_buffer, pdu_len);

    if (bytes_sent <= 0) {
        debug_print("RP: Failed to send PDU\n");
    } else if (bytes_sent == pdu_len) {
        debug_print("RP: No BVLC??\n");
    } else if (bytes_sent != pdu_len + bvlc_len) {
        debug_print("RP: Partially Failed to send PDU (%d/%d)\n", bytes_sent, pdu_len);
    }
    return;
    bytes_sent = datalink_send_pdu(
        requester_addr, &npdu_data, &pdu_buffer[0], pdu_len);
}
