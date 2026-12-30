#ifndef BACNET_DEVICE_HPP
#define BACNET_DEVICE_HPP

#include <map>
#include <vector>
#include <functional>


#include "bacnet/create_object.h"


#include "bacnet/basic/services.h"
#include "bacnet/basic/binding/address.h"
/* include the device object */
#include "bacnet/basic/object/device.h"
#include "bacnet/basic/object/acc.h"
#include "bacnet/basic/object/access_credential.h"
#include "bacnet/basic/object/access_door.h"
#include "bacnet/basic/object/access_point.h"
#include "bacnet/basic/object/access_rights.h"
#include "bacnet/basic/object/access_user.h"
#include "bacnet/basic/object/access_zone.h"
#include "bacnet/basic/object/ai.h"
#include "bacnet/basic/object/ao.h"
#include "bacnet/basic/object/av.h"
#include "bacnet/basic/object/alert_enrollment.h"
#include "bacnet/basic/object/averaging.h"
#include "bacnet/basic/object/auditlog.h"
#include "bacnet/basic/object/bi.h"
#include "bacnet/basic/object/bo.h"
#include "bacnet/basic/object/bv.h"
#include "bacnet/basic/object/calendar.h"
#include "bacnet/basic/object/command.h"
#include "bacnet/basic/object/credential_data_input.h"
#include "bacnet/basic/object/program.h"
#include "bacnet/basic/object/lc.h"
#include "bacnet/basic/object/lsp.h"
#include "bacnet/basic/object/lsz.h"
#include "bacnet/basic/object/ms-input.h"
#include "bacnet/basic/object/mso.h"
#include "bacnet/basic/object/msv.h"
#include "bacnet/basic/object/osv.h"
#include "bacnet/basic/object/piv.h"
#include "bacnet/basic/object/schedule.h"
#include "bacnet/basic/object/structured_view.h"
#include "bacnet/basic/object/trendlog.h"
#include "bacnet/basic/object/nc.h"
#include "bacnet/basic/object/bacfile.h"
#include "bacnet/basic/object/bitstring_value.h"
#include "bacnet/basic/object/csv.h"
#include "bacnet/basic/object/iv.h"
#include "bacnet/basic/object/time_value.h"
#include "bacnet/basic/object/timer.h"
#include "bacnet/basic/object/loop.h"
#include "bacnet/basic/object/channel.h"
#include "bacnet/basic/object/program.h"
#include "bacnet/basic/object/lo.h"
#include "bacnet/basic/object/blo.h"
#include "bacnet/basic/object/netport.h"
#include "bacnet/basic/object/color_object.h"
#include "bacnet/basic/object/color_temperature.h"

class CustomObjects{
public:
//    static std::vector<BACnet_Create_Object_Data> object_list;
    static object_functions objectList[];
    static int declare_objects(BACnet_Create_Object_Data *objArray,int len);
    static int declare_default_objects();
    static void device_init();

    class Device{
    public:
        static uint32_t objectInstanceNumber;// = 260001;
        static BACnet_Character_String deviceName;
        static BACnetDeviceStatus systemStatus;// = STATUS_OPERATIONAL;
        static uint16_t vendorIdentifier;// = BACNET_VENDOR_ID;
        static char applicationSoftwareVersion[MAX_DEV_VER_LEN + 1];// = "1.0";
        static char description[MAX_DEV_DESC_LEN + 1];// = "server";
        static char firmwareRevision[MAX_DEV_VER_LEN + 1];// = BACNET_VERSION_TEXT;
        static char location[MAX_DEV_LOC_LEN + 1];// = "USA";
        static char modelName[MAX_DEV_MOD_LEN + 1];// = "GNU";
        static char serialNumber[MAX_DEV_DESC_LEN + 1];// = "BACnetDMcN56RBkeDJuNfxn3M44tfC2Y";
        static char vendorName[33];
        static uint8_t deviceUUID[16];
        static BACnetSegmentation segmentation_supported;

        static uint64_t getMaxApduAccepted();
        static uint64_t getVendorIdentifier();
        static uint32_t getUtcOffset();
        static void updateTime();

        static std::map<BACnetPropertyIdentifier, char*> propMapCharstringPointers;
        static std::map<BACnetPropertyIdentifier, std::function<uint64_t()>> propMapUint64;


        static int read_property(BACnet_Read_Property_Data *rpdata);
    };
    class AnalogInput;
//    class AnalogOutput;
};

#endif // BACNET_DEVICE_HPP
