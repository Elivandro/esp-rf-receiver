#include "config.h"
#include <cstdlib>

namespace Config {
    const char* ssid = WIFI_SSID;
    const char* password = WIFI_PASS;

    const char* deviceName = DEVICE_NAME;
    unsigned long cooldownAlexaMs = std::strtoul(ALEXA_COOLDOWN_MS, nullptr, 10);
}