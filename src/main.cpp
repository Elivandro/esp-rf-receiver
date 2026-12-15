#include <Arduino.h>
#include "config.h"
#include "RFManager.h"
#include "AlexaManager.h"


RFManager rfManager(Config::PIN_RF_RX, Config::PIN_RF_TX, Config::RF_REPEAT_TRANSMIT);
AlexaManager alexa(Config::ssid, Config::password, Config::deviceName);

unsigned long ultimoDisparoAlexa = 0;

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

    RFSignal padrao;
    padrao.value = Config::DEFAULT_VALUE;
    padrao.bits = Config::DEFAULT_BITS;
    padrao.protocol = Config::DEFAULT_PROTOCOL;
    padrao.pulseLength = Config::DEFAULT_PULSE;
    rfManager.setLastSignal(padrao);

    alexa.begin();

    Serial.println("===================================================");
    Serial.println("Sistema RF + Alexa iniciado.");
    Serial.println("Diga: 'Alexa, liga o Portao'");
    Serial.println("Ou aperte o controle perto do receptor para capturar outro sinal.");
    Serial.println("===================================================");
}

void loop() {
    alexa.handle();

    if (rfManager.checkIncomingSignal()) {
        printSignalInfo(rfManager.getLastSignal());
    }

    if (alexa.consumeTrigger()) {
        unsigned long agora = millis();
        if (ultimoDisparoAlexa == 0 || agora - ultimoDisparoAlexa >= Config::cooldownAlexaMs) {
            ultimoDisparoAlexa = agora;
            Serial.println(rfManager.transmitLastSignal()
                ? "Alexa: sinal RF enviado!"
                : "Alexa: erro, nenhum sinal valido.");
        }
    }

    handleSerialCommands();
}