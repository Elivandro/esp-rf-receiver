#pragma once

namespace Config {
    constexpr int PIN_RF_TX = 4;
    constexpr int PIN_RF_RX = 5;
    constexpr int RF_REPEAT_TRANSMIT = 6;
    constexpr unsigned long SERIAL_BAUD = 115200;

    // Wi-Fi (2,4 GHz)
    extern const char* ssid;
    extern const char* password;

    // Alexa
    extern const char* deviceName;
    extern unsigned long cooldownAlexaMs;

    // Sinal padrão (usado até você capturar outro)
    constexpr unsigned long DEFAULT_VALUE = 123456789;
    constexpr unsigned int  DEFAULT_BITS = 28;
    constexpr unsigned int  DEFAULT_PROTOCOL = 6;
    constexpr unsigned int  DEFAULT_PULSE = 482;
}
