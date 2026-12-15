#pragma once

#include <RCSwitch.h>

struct RFSignal {
    unsigned long value = 0;
    unsigned int bits = 0;
    unsigned int protocol = 0;
    unsigned int pulseLength = 0;

    bool isValid() const {
        return value != 0 && bits > 0;
    }
};

class RFManager {
public:
    RFManager(int rxPin, int txPin, int repeatTransmit = 6);

    void begin();
    bool checkIncomingSignal();
    bool transmitLastSignal();
    bool transmitSignal(const RFSignal& signal);
    void setLastSignal(const RFSignal& signal);
    RFSignal getLastSignal() const;

private:
    RCSwitch _rfSwitch;
    int _rxPin;
    int _txPin;
    int _repeatTransmit;
    RFSignal _lastSignal;
};
