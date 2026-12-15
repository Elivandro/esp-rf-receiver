#include "RFManager.h"

RFManager::RFManager(int rxPin, int txPin, int repeatTransmit)
    : _rxPin(rxPin), _txPin(txPin), _repeatTransmit(repeatTransmit) {}

void RFManager::begin() {
    _rfSwitch.enableReceive(_rxPin);
    _rfSwitch.enableTransmit(_txPin);
    _rfSwitch.setRepeatTransmit(_repeatTransmit);
}

bool RFManager::checkIncomingSignal() {
    if (!_rfSwitch.available()) {
        return false;
    }

    unsigned long receivedValue = _rfSwitch.getReceivedValue();
    bool captured = false;

    if (receivedValue != 0) {
        _lastSignal.value = receivedValue;
        _lastSignal.bits = _rfSwitch.getReceivedBitlength();
        _lastSignal.protocol = _rfSwitch.getReceivedProtocol();
        _lastSignal.pulseLength = _rfSwitch.getReceivedDelay();
        captured = true;
    }

    _rfSwitch.resetAvailable();
    return captured;
}

bool RFManager::transmitLastSignal() {
    return transmitSignal(_lastSignal);
}

bool RFManager::transmitSignal(const RFSignal& signal) {
    if (!signal.isValid()) {
        return false;
    }

    // Pausa o receptor para não capturar o próprio sinal transmitido
    _rfSwitch.disableReceive();

    _rfSwitch.setProtocol(signal.protocol);
    _rfSwitch.setPulseLength(signal.pulseLength);
    _rfSwitch.send(signal.value, signal.bits);

    // Reativa o receptor
    _rfSwitch.enableReceive(_rxPin);
    return true;
}

RFSignal RFManager::getLastSignal() const {
    return _lastSignal;
}

void RFManager::setLastSignal(const RFSignal& signal) {
    _lastSignal = signal;
}