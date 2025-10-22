#ifndef DUALSHOCK5_H
#define DUALSHOCK5_H

#include <Arduino.h>
#include <PS5USB.h> 

class DualShock5 
{
    public:
        DualShock5(const DualShock5&)            = delete;
        DualShock5& operator=(const DualShock5&) = delete;
        DualShock5(DualShock5&&)                 = delete;
        DualShock5& operator=(DualShock5&&)      = delete;

        static DualShock5& instance();

        PS5USB* operator->()             { return &ps5; }
        const PS5USB* operator->() const { return &ps5; }

        bool init();
        void task();

    private:
        DualShock5();

        USB usb;
        PS5USB ps5;
};

#endif // DUALSHOCK5_H