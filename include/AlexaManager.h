#pragma once

#include <fauxmoESP.h>

class AlexaManager {
public:
    AlexaManager(const char* ssid,
        const char* pass,
        const char* deviceName
    );

    bool begin(); 
    void handle();
    bool consumeTrigger();

private:
    const char* _ssid;
    const char* _pass;
    const char* _deviceName;
    fauxmoESP _fauxmo;
    volatile bool _trigger = false;
};