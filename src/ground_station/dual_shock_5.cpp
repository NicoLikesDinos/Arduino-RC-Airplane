#include "ground_station/dual_shock_5.h"

DualShock5& DualShock5::instance()
{
    static DualShock5 inst;
    return inst;
}

DualShock5::DualShock5()
    : usb(),
      ps5(&usb)
{

}

bool DualShock5::init()
{
    return usb.Init() == 0;
}

void DualShock5::task()
{
    usb.Task();
}