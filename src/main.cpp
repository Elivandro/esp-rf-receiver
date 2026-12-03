#include <Arduino.h>
#include "Config.h"
#include "RFManager.h"

RFManager rfManager(Config::PIN_RF_RX, Config::PIN_RF_TX, Config::RF_REPEAT_TRANSMIT);

void printSignalInfo(const RFSignal& signal) {
    Serial.println("\n>>> SINAL RF CAPTURADO <<<");
    Serial.printf("Valor: %lu | Bits: %u | Protocolo: %u | Pulso: %u us\n",
                  signal.value, signal.bits, signal.protocol, signal.pulseLength);
    Serial.println("-> Digite 't' + ENTER para testar o envio.");
    Serial.println("---------------------------------------------------");
}

void handleSerialCommands() {
    if (!Serial.available()) return;

    char cmd = Serial.read();
    if (cmd == 't' || cmd == 'T') {
        Serial.println("Transmitindo sinal...");
        if (rfManager.transmitLastSignal()) {
            Serial.println("Sinal enviado com sucesso!");
        } else {
            Serial.println("Erro: Nenhum sinal valido armazenado.");
        }
    }
}

void setup() {
    Serial.begin(Config::SERIAL_BAUD);
    delay(2000);

    rfManager.begin();

    Serial.println("===================================================");
    Serial.println("Sistema RF Modularizado Iniciado.");
    Serial.println("1. Aperte o controle original perto do receptor.");
    Serial.println("2. Digite 't' + ENTER para clonar o disparo.");
    Serial.println("===================================================");
}

void loop() {
    if (rfManager.checkIncomingSignal()) {
        printSignalInfo(rfManager.getLastSignal());
    }

    handleSerialCommands();
}
