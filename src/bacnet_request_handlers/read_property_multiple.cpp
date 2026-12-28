#include "../bacnet_handlers.hpp"

void bacnet_handlers::read_property_multiple(
    uint8_t *service_request,
    uint16_t service_len,
    BACNET_ADDRESS *src,
    BACNET_CONFIRMED_SERVICE_DATA *service_data)
{
    uint8_t Temp_Buf[MAX_APDU] = { 0 };
    std::memset(Temp_Buf,0,MAX_APDU);

    bool berror = false;
    int len = 0;
    uint16_t copy_len = 0;
    uint16_t decode_len = 0;
    int pdu_len = 0;
    BACNET_NPDU_DATA npdu_data;
    int bytes_sent;
    BACNET_ADDRESS my_address;
    BACNET_RPM_DATA rpmdata;
    int apdu_len = 0;
    int npdu_len = 0;
    int tag_len = 0;
    int error = 0;

    if (service_data==NULL) {
        return;
    }
    datalink_get_my_address(&my_address);
    npdu_encode_npdu_data(&npdu_data, false, (BACNET_MESSAGE_PRIORITY)(service_data->priority));
    npdu_len = npdu_encode_pdu(
        &Handler_Transmit_Buffer[0], src, &my_address, &npdu_data);
    if (service_len == 0) {
        rpmdata.error_code = ERROR_CODE_REJECT_MISSING_REQUIRED_PARAMETER;
        error = BACNET_STATUS_REJECT;
        debug_print("RPM: Missing Required Parameter. Sending Reject!\n");
    } else if (service_data->segmented_message) {
        rpmdata.error_code = ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
        error = BACNET_STATUS_ABORT;
        debug_print("RPM: Segmented message. Sending Abort!\r\n");
    } else {
        /* decode apdu request & encode apdu reply
           encode complex ack, invoke id, service choice */
        apdu_len = rpm_ack_encode_apdu_init(
            &Handler_Transmit_Buffer[npdu_len], service_data->invoke_id);

        for (;;) {
            /* Start by looking for an object ID */
            len = rpm_decode_object_id(
                &service_request[decode_len], service_len - decode_len,
                &rpmdata);
            if (len >= 0) {
                /* Got one so skip to next stage */
                decode_len += len;
            } else {
                /* bad encoding - skip to error/reject/abort handling */
                debug_print("RPM: Bad Encoding.\n");
                error = len;
                /* The berror flag ensures that
                    both loops will be broken! */
                berror = true;
                break;
            }

            /* Test for case of indefinite Device object instance */
            if ((rpmdata.object_type == OBJECT_DEVICE) &&
                (rpmdata.object_instance == BACNET_MAX_INSTANCE)) {
                rpmdata.object_instance = Device_Object_Instance_Number();
            }
#if (BACNET_PROTOCOL_REVISION >= 17)
            /* When the object-type in the Object Identifier parameter
               contains the value NETWORK_PORT and the instance in the
               'Object Identifier' parameter contains the value 4194303,
               the responding BACnet-user shall treat the Object Identifier
               as if it correctly matched the local Network Port object
               representing the network port through which the request was
               received. This allows the network port instance of the
               network port that was used to receive the request to be
               determined. */
            if ((rpmdata.object_type == OBJECT_NETWORK_PORT) &&
                (rpmdata.object_instance == BACNET_MAX_INSTANCE)) {
                rpmdata.object_instance = Network_Port_Index_To_Instance(0);
            }
#endif
            /* Stick this object id into the reply - if it will fit */
            len = rpm_ack_encode_apdu_object_begin(Temp_Buf, &rpmdata);
            copy_len = memcopy(
                &Handler_Transmit_Buffer[npdu_len], Temp_Buf, apdu_len,
                len, MAX_APDU);
            if (copy_len == 0) {
                debug_print("RPM: Response too big!\n");
                rpmdata.error_code =
                    ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                error = BACNET_STATUS_ABORT;
                berror = true;
                break;
            }
            apdu_len += copy_len;
            /* do each property of this object of the RPM request */
            for (;;) {
                /* Fetch a property */
                len = rpm_decode_object_property(
                    &service_request[decode_len], service_len - decode_len,
                    &rpmdata);
                if (len < 0) {
                    /* bad encoding - skip to error/reject/abort handling */
                    debug_print("RPM: Bad Encoding.\n");
                    error = len;
                    /* The berror flag ensures that
                        both loops will be broken! */
                    berror = true;
                    break;
                }
                decode_len += len;
                /* handle the special properties */
                if ((rpmdata.object_property == PROP_ALL) ||
                    (rpmdata.object_property == PROP_REQUIRED) ||
                    (rpmdata.object_property == PROP_OPTIONAL)) {
                    struct special_property_list_t property_list;
                    unsigned property_count = 0;
                    BACNET_PROPERTY_ID special_object_property;

                    if (!Device_Valid_Object_Id(
                            rpmdata.object_type, rpmdata.object_instance)) {
                        len = RPM_Encode_Property(
                            &Handler_Transmit_Buffer[npdu_len],
                            (uint16_t)apdu_len, MAX_APDU, &rpmdata, Temp_Buf);
                        if (len > 0) {
                            apdu_len += len;
                        } else {
                            debug_print("RPM: Too full (type1) for property!\n");
                            error = len;
                            /* The berror flag ensures that
                               both loops will be broken! */
                            berror = true;
                            break;
                        }
                    } else if (rpmdata.array_index != BACNET_ARRAY_ALL) {
                        /* No array index options for this special property.
                           Encode error for this object property response */
                        len = rpm_ack_encode_apdu_object_property(
                            &Temp_Buf[0], rpmdata.object_property,
                            rpmdata.array_index);

                        copy_len = memcopy(
                            &Handler_Transmit_Buffer[npdu_len],
                            &Temp_Buf[0], apdu_len, len, MAX_APDU);

                        if (copy_len == 0) {
                            debug_print(
                                "RPM: Too full to encode property!\n");
                            rpmdata.error_code =
                                ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                            error = BACNET_STATUS_ABORT;
                            /* The berror flag ensures that
                               both loops will be broken! */
                            berror = true;
                            break;
                        }

                        apdu_len += len;
                        len = rpm_ack_encode_apdu_object_property_error(
                            &Temp_Buf[0], ERROR_CLASS_PROPERTY,
                            ERROR_CODE_PROPERTY_IS_NOT_AN_ARRAY);

                        copy_len = memcopy(
                            &Handler_Transmit_Buffer[npdu_len],
                            &Temp_Buf[0], apdu_len, len, MAX_APDU);

                        if (copy_len == 0) {
                            debug_print("RPM: Too full to encode error!\n");
                            rpmdata.error_code =
                                ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                            error = BACNET_STATUS_ABORT;
                            /* The berror flag ensures that
                               both loops will be broken! */
                            berror = true;
                            break;
                        }
                        apdu_len += len;
                    } else {
                        special_object_property = rpmdata.object_property;
                        Device_Objects_Property_List(
                            rpmdata.object_type, rpmdata.object_instance,
                            &property_list);
                        property_count = RPM_Object_Property_Count(
                            &property_list, special_object_property);

                        if (property_count == 0) {
                            /* Only happens with the OPTIONAL property */
                            /* 135-2016bl-2. Clarify ReadPropertyMultiple
                               response on OPTIONAL when empty. */
                            /* If no optional properties are supported then
                               an empty 'List of Results' shall be returned
                               for the specified property, except if the
                               object does not exist. */
                            if (!Device_Valid_Object_Id(
                                    rpmdata.object_type,
                                    rpmdata.object_instance)) {
                                len = RPM_Encode_Property(
                                    &Handler_Transmit_Buffer[npdu_len],
                                    (uint16_t)apdu_len, MAX_APDU, &rpmdata, &Temp_Buf[0]);
                                if (len > 0) {
                                    apdu_len += len;
                                } else {
                                    debug_print(
                                        "RPM: Too full (type2) for property!\n");
                                    error = len;
                                    /* The berror flag ensures that
                                       both loops will be broken! */
                                    berror = true;
                                    break;
                                }
                            }
                        } else {
                            for (unsigned int index = 0; index < property_count; index++) {
                                rpmdata.object_property =
                                    RPM_Object_Property(
                                        &property_list,
                                        special_object_property, index);
//                                    debug_print("obj_property %d\n",rpmdata.object_property);
                                len = RPM_Encode_Property(
                                    &Handler_Transmit_Buffer[npdu_len],
                                    (uint16_t)apdu_len, MAX_APDU, &rpmdata, &Temp_Buf[0]);
//                                    hexlog(Handler_Transmit_Buffer, apdu_len);
                                if (len > 0) {
                                    apdu_len += len;
                                } else {
                                    debug_print(
                                        "RPM: Too full (type3) for property! error code:%d\n",len);
                                    error = len;
                                    /* The berror flag ensures that
                                       both loops will be broken! */
                                    berror = true;
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    /* handle an individual property */
                    len = RPM_Encode_Property(
                        &Handler_Transmit_Buffer[npdu_len],
                        (uint16_t)apdu_len, MAX_APDU, &rpmdata, &Temp_Buf[0]);
                    if (len > 0) {
                        apdu_len += len;
                    } else {
                        debug_print(
                            "RPM: Too full for individual property!\n");
                        error = len;
                        /* The berror flag ensures that
                           both loops will be broken! */
                        berror = true;
                        break;
                    }
                }

                if (bacnet_is_closing_tag_number(
                        &service_request[decode_len],
                        service_len - decode_len, 1, &tag_len)) {
                    /* Reached end of property list so cap the result list
                     */
                    decode_len += tag_len;
                    len = rpm_ack_encode_apdu_object_end(&Temp_Buf[0]);
                    copy_len = memcopy(
                        &Handler_Transmit_Buffer[npdu_len], &Temp_Buf[0],
                        apdu_len, len, MAX_APDU);
                    if (copy_len == 0) {
                        debug_print(
                            "RPM: Too full to encode object end!\n");
                        rpmdata.error_code =
                            ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                        error = BACNET_STATUS_ABORT;
                        /* The berror flag ensures that
                           both loops will be broken! */
                        berror = true;
                        break;
                    } else {
                        apdu_len += copy_len;
                    }
                    /* finished with this property list */
                    break;
                }
            }
            if (berror) {
                break;
            }
            if (decode_len >= service_len) {
                /* Reached the end so finish up */
                break;
            }
        }
        /* If not having an error so far, check the remaining space. */
        if (!berror) {
            if (apdu_len > service_data->max_resp) {
                /* too big for the sender - send an abort */
                rpmdata.error_code =
                    ERROR_CODE_ABORT_SEGMENTATION_NOT_SUPPORTED;
                error = BACNET_STATUS_ABORT;
                debug_print("RPM: Message too large.  Sending Abort!\n");
            }
        }
    }
    /* Error fallback. */
    if (error) {
        switch (error){
            case BACNET_STATUS_ABORT:
                apdu_len = abort_encode_apdu(
                    &Handler_Transmit_Buffer[npdu_len], service_data->invoke_id,
                    abort_convert_error_code(rpmdata.error_code), true);
                debug_print("RPM: Sending Abort!\n");
                break;
            case BACNET_STATUS_ERROR:
                apdu_len = bacerror_encode_apdu(
                    &Handler_Transmit_Buffer[npdu_len], service_data->invoke_id,
                    SERVICE_CONFIRMED_READ_PROP_MULTIPLE, rpmdata.error_class,
                    rpmdata.error_code);
                debug_print("RPM: Sending Error!\n");
                break;
            case BACNET_STATUS_REJECT:
                apdu_len = reject_encode_apdu(
                    &Handler_Transmit_Buffer[npdu_len], service_data->invoke_id,
                    reject_convert_error_code(rpmdata.error_code));
                debug_print("RPM: Sending Reject!\n");
                break;
        }

    }
    pdu_len = apdu_len + npdu_len;
    bytes_sent = datalink_send_pdu(
        src, &npdu_data, &Handler_Transmit_Buffer[0], pdu_len);
//        hexlog(Handler_Transmit_Buffer, pdu_len);
    if (bytes_sent <= 0) {
        printf("RPM: Failed to send PDU\n");
    }
    else if (bytes_sent != pdu_len) {
        printf("RPM: Partially Failed to send PDU (%d/%d)\n",bytes_sent, pdu_len);
    }
    return;
    bytes_sent = bvlc_send_pdu(
        src, &npdu_data, &Handler_Transmit_Buffer[0], pdu_len);
}
