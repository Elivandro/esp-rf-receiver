#include "AlexaManager.h"

AlexaManager::AlexaManager(const char* ssid, const char* pass, const char* deviceName)
    : _ssid(ssid), _pass(pass), _deviceName(deviceName) {}

bool AlexaManager::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(_ssid, _pass);

    Serial.print("Conectando ao Wi-Fi");
    unsigned long inicio = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - inicio < 20000) {
        delay(500);
        Serial.print(".");
    }
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nFalha ao conectar no Wi-Fi.");
        return false;
    }
    Serial.printf("\nConectado! IP: %s\n", WiFi.localIP().toString().c_str());

    _fauxmo.createServer(true);
    _fauxmo.setPort(80);
    _fauxmo.enable(true);
    _fauxmo.addDevice(_deviceName);

    // roda na task do servidor: só marca o pedido, sem transmitir aqui
    _fauxmo.onSetState([this](unsigned char id, const char* nome, bool estado, unsigned char valor) {
        Serial.printf("Alexa: %s -> %s\n", nome, estado ? "ON" : "OFF");
        _trigger = true;
    });
    return true;
}

void AlexaManager::handle() {
    _fauxmo.handle();
}

bool AlexaManager::consumeTrigger() {
    if (!_trigger) return false;
    _trigger = false;
    return true;
}