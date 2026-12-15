# ESP RF Receiver

Projeto para o **ESP32-S3 YD ESP32-S3** que recebe sinais RF, guarda o último código válido e retransmite o mesmo sinal por um módulo transmissor. O sistema também pode ser acionado por uma voz da Amazon Alexa por meio da integração local com o emulador Fauxmo.

## Funcionalidades

- Recebe códigos de controles RF 433 MHz.
- Exibe no monitor serial o valor, quantidade de bits, protocolo e comprimento do pulso.
- Guarda o último sinal RF recebido na memória do firmware.
- Retransmite o último sinal recebido com o módulo transmissor.
- Permite testar a transmissão digitando `t` no monitor serial.
- Disponibiliza um dispositivo chamado configurável para Alexa.
- Protege contra disparos muito próximos por meio de um tempo de espera configurável.
- Inicia com um sinal padrão até que um novo controle seja capturado.
- Interrompe temporariamente a recepção durante a transmissão para evitar capturar o próprio sinal.

## Tecnologias e componentes utilizados

- **Placa:** YD ESP32-S3 / ESP32-S3 DevKitC-1.
- **Framework:** Arduino, através do PlatformIO.
- **Plataforma:** Espressif32.
- **Linguagem:** C++.
- **Recepção/transmissão RF:** biblioteca `sui77/rc-switch` (RCSwitch).
- **Integração com Alexa:** biblioteca `vintlabs/FauxmoESP`.
- **Rede Wi-Fi:** Wi-Fi nativo do ESP32 e redes 2,4 GHz.
- **Serviço local assíncrono:** `esphome/AsyncTCP-esphome` e `esphome/ESPAsyncWebServer-esphome`.
- **Monitor serial:** 115200 baud.
- **Configuração:** arquivo `.env`, convertido em constantes de compilação pelo script `load_env.py`.

## Ligações dos módulos

Os pinos utilizados estão definidos em `include/config.h`:

| Componente | Pino do ESP32-S3 |
|---|---|
| Receptor RF 433 MHz — DATA | GPIO 5 |
| Transmissor RF 433 MHz — DATA | GPIO 4 |

Alimente os módulos conforme a tensão especificada pelo fabricante e conecte todos os GNDs em comum com o ESP32-S3.

> Confirme o pino DATA do receptor e do transmissor. Alguns módulos podem exigir 5 V no lado do receptor/transmissor e 3,3 V no sinal digital, conforme a documentação do componente.

## Configuração

Copie o arquivo de exemplo:

```bash
cp .env.example .env
```

Edite o `.env`:

```dotenv
WIFI_SSID=nome-da-rede
WIFI_PASS=senha-da-rede
DEVICE_NAME=Portao
ALEXA_COOLDOWN_MS=5000
```

Configurações:

- `WIFI_SSID`: nome da rede Wi-Fi de 2,4 GHz.
- `WIFI_PASS`: senha da rede.
- `DEVICE_NAME`: nome que será exibido na Alexa. No código atual, uma voz equivalente pode ser “Alexa, liga o Portao”.
- `ALEXA_COOLDOWN_MS`: intervalo mínimo, em milissegundos, entre acionamentos pela Alexa.

O `.env` é ignorado pelo Git. Não publique credenciais reais.

## Pré-requisitos

Instale uma das opções abaixo:

- [Visual Studio Code](https://code.visualstudio.com/) com a extensão **PlatformIO IDE**, ou
- [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html).

O projeto utiliza USB, cabo de dados e drivers compatíveis com o chipset USB da placa.

## Como executar no VS Code

1. Abra a pasta do repositório no VS Code.
2. Aguarde o PlatformIO instalar a plataforma e as bibliotecas.
3. Conecte o ESP32-S3 ao computador.
4. Selecione o ambiente `yd-esp32-s3`.
5. Clique em **Build** para compilar.
6. Clique em **Upload** para gravar o firmware.
7. Abra o **Serial Monitor** em 115200 baud.

## Como executar pelo terminal

Na raiz do projeto:

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

Para compilar e enviar em um único comando:

```bash
pio run --target upload && pio device monitor --baud 115200
```

Se houver mais de uma porta serial, informe a porta na gravação e no monitor:

```bash
pio run --target upload --upload-port /dev/ttyACM0
pio device monitor --port /dev/ttyACM0 --baud 115200
```

## Uso

### Capturar e retransmitir um sinal RF

1. Inicialize o firmware e abra o monitor serial.
2. Pressione o botão do controle próximo ao receptor RF.
3. O monitor exibirá o valor, o número de bits, o protocolo e o pulso capturados.
4. Digite `t` e pressione Enter para retransmitir o último sinal.

Até que um sinal seja capturado, o projeto usa o seguinte sinal padrão:

- Valor: `123456789`
- Bits: `28`
- Protocolo: `6`
- Pulso: `482 us`

### Controlar pela Alexa

1. Conecte o ESP32-S3 à mesma rede Wi-Fi usada pela Alexa.
2. Reinicie ou ligue o dispositivo.
3. Confirme no monitor serial que o endereço IP foi obtido.
4. Na Alexa ou no aplicativo Alexa, solicite a descoberta de novos dispositivos.
5. Procure pelo nome definido em `DEVICE_NAME`.
6. Use o nome descoberto, por exemplo:

```text
Alexa, liga o Portao
```

Quando Alexa envia o estado ligado, o ESP32 retransmite o último sinal RF. O intervalo entre acionamentos é limitado por `ALEXA_COOLDOWN_MS`.

## Estrutura do projeto

```text
include/
  AlexaManager.h       Interface da integração com Alexa
  RFManager.h          Interface de recepção e transmissão RF
  config.h             Pinos e parâmetros gerais
src/
  AlexaManager.cpp     Conexão Wi-Fi e descoberta Fauxmo
  RFManager.cpp        Captura e retransmissão com RCSwitch
  config.cpp           Valores carregados pelo .env
  main.cpp             Inicialização e fluxo principal
load_env.py            Converte valores do .env em macros de compilação
platformio.ini         Ambiente, placa e dependências
.env.example           Modelo das variáveis necessárias
```