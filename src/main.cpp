#include <Arduino.h>
#include <RCSwitch.h>

RCSwitch mySwitch = RCSwitch();

const int PIN_RX = 4;
const int PIN_TX = 5;

unsigned long lastValue = 0;
unsigned int lastBit = 0;
unsigned int lasProtocol = 0;
unsigned int lastPulse = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);

  mySwitch.enableReceive(PIN_RX);
  mySwitch.enableTransmit(PIN_TX);
  mySwitch.setRepeatTransmit(10);

  Serial.println("===================================================");
  Serial.println("SISTEMA PRONTO (RX: GPIO 4 | TX: GPIO 5)");
  Serial.println("1. Aperte o controle original perto do receptor.");
  Serial.println("2. Digite 't' e aperte ENTER para enviar o clone.");
  Serial.println("===================================================");
}

void loop() {
  // 1. MODO RECEPCAO (Captura o controle original)
  if (mySwitch.available()) {
    unsigned long valor = mySwitch.getReceivedValue();

    if (valor == 0) {
      Serial.println("Sinal desconhecido ou Rolling Code.");
    } else {
      lastValue = valor;
      lastBit = mySwitch.getReceivedBitlength();
      lasProtocol = mySwitch.getReceivedProtocol();
      lastPulse = mySwitch.getReceivedDelay();

      Serial.println("\n>>> CODIGO CAPTURADO E SALVO NA MEMORIA <<<");
      Serial.print("Valor: "); Serial.println(lastValue);
      Serial.print("Bits: "); Serial.println(lastBit);
      Serial.print("Protocolo: "); Serial.println(lasProtocol);
      Serial.print("PulseLength: "); Serial.println(lastPulse);
      Serial.println("-> Digite 't' + ENTER para testar a abertura!");
      Serial.println("---------------------------------------------------");
    }
    mySwitch.resetAvailable();
  }

  // 2. MODO TRANSMISSAO (Dispara o clone ao digitar 't')
  if (Serial.available() > 0) {
    char comando = Serial.read();

    if (comando == 't' || comando == 'T') {
      if (lastValue == 0) {
        Serial.println("Nenhum codigo capturado ainda! Aperte o controle primeiro.");
      } else {
        Serial.println("Enviando sinal clonado pelo GPIO 5...");

        mySwitch.disableReceive();

        mySwitch.setProtocol(lasProtocol);
        mySwitch.setPulseLength(lastPulse);
        mySwitch.send(lastValue, lastBit);

        // Reativa a recepcao
        mySwitch.enableReceive(PIN_RX);
        Serial.println("Sinal enviado com sucesso!");
      }
    }
  }
}
