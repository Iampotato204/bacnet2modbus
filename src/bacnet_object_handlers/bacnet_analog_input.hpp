#ifndef BACNET_ANALOG_INPUT_HPP
#define BACNET_ANALOG_INPUT_HPP

#include <map>
#include <vector>
#include <functional>


#include "bacnet/create_object.h"
#include "bacnet_device.hpp"


class CustomObjects::AnalogInput{
public:
    static int read_property(BACnet_Read_Property_Data *rpdata);

};

#endif // BACNET_ANALOG_INPUT_HPP
