#ifndef LIGHTING_MANAGER_H
#define LIGHTING_MANAGER_H

#include <string>

class LightingManager
{
    private:
        std::string ip_address;
        bool light_is_on;

        bool sendHttpCommand(const std::string& path);

    public:
        explicit LightingManager(const std::string& ip_address);

        bool turnOn();
        bool turnOff();
        bool toggle();
        bool refreshState();   // queries the plug for its actual current state

        bool isOn() const;
};

#endif