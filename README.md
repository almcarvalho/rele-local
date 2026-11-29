# 📡 ESP32 WiFi Control – Automação sem Internet

Projeto desenvolvido pela **LC Sistemas**, utilizando ESP32 para controlar dispositivos remotamente através de uma rede Wi-Fi própria, sem necessidade de internet, roteador ou aplicativo instalado no celular.

<img width="100%" alt="ESP32 WiFi Control" src="https://github.com/user-attachments/assets/f63b83c6-3b69-46ef-9b7f-13a93504571a" />

## 🚀 Funcionalidades

- Criação de uma rede Wi-Fi própria (Access Point).
- Servidor web hospedado no próprio ESP32.
- Interface responsiva para celulares e computadores.
- Monitoramento da intensidade do sinal Wi-Fi de 0 a 100%.
- Atualização das informações a cada 500 ms, após cada consulta.
- Contador de dispositivos conectados.
- Acionamento do relé por 1,5 segundo.
- Monitoramento do estado do relé.
- Identificação de perda de conexão.
- Possibilidade de utilização de antena externa para aumentar o alcance.

## 🛠️ Componentes utilizados

- ESP32 (preferencialmente com conector para antena externa).
- Antena Wi-Fi de 2,4 GHz.
- Módulo relé compatível com sinal lógico de 3,3 V.
- Conversor de tensão LM2596, caso necessário.
- Fonte de alimentação ou pack de baterias.
- Jumpers para conexão.

## 📚 Bibliotecas

As bibliotecas utilizadas já estão disponíveis no pacote de placas ESP32 da Arduino IDE.

```cpp
#include <WiFi.h>
#include <WebServer.h>
#include <esp_wifi.h>
```

Não é necessário instalar bibliotecas adicionais.

## 🔌 Esquema elétrico

| ESP32 | Módulo relé |
|---|---|
| GPIO 32 | IN |
| GND | GND |
| Alimentação compatível | VCC |

O código está configurado para um relé acionado em nível lógico HIGH.

```cpp
#define PIN_RELE 32
#define RELE_ON HIGH
#define RELE_OFF LOW
```

Caso seu módulo seja acionado em LOW, inverta os valores de `RELE_ON` e `RELE_OFF`.

## 📱 Como utilizar

1. Abra o código na Arduino IDE.
2. Selecione a placa ESP32 correspondente.
3. Compile e envie o programa.
4. Ligue o ESP32.
5. Abra as configurações de Wi-Fi do celular.
6. Conecte-se à rede abaixo.

**Rede:** ESP32-CONTROLE

**Senha:** 12345678

7. Abra o navegador e acesse:

http://192.168.4.1

8. Clique em **ACIONAR RELÉ**.

O relé será desligado automaticamente após 1,5 segundo.

Caso o celular informe que a rede não possui internet, mantenha-se conectado a ela.

## 📶 Intensidade do sinal

O ESP32 utiliza o RSSI dos dispositivos conectados para calcular uma porcentagem aproximada da intensidade do sinal.

| Intensidade | Qualidade |
|---|---|
| 90% a 100% | 🟢 Excelente |
| 70% a 89% | 🟢 Bom |
| 50% a 69% | 🟡 Regular |
| 30% a 49% | 🟠 Fraco |
| 0% a 29% | 🔴 Muito fraco |

A conversão considera -100 dBm como 0% e -50 dBm como 100%.

Quando existem vários dispositivos conectados, o código utiliza o RSSI do primeiro dispositivo da lista.

## 🌐 Endpoints da API

| Método | Rota | Função |
|---|---|---|
| GET | `/` | Interface web |
| GET | `/status` | Consultar sinal, clientes e relé |
| POST | `/acionar` | Acionar o relé |

Exemplo de retorno da rota `/status`:

```json
{
  "sinal": 85,
  "clientes": 1,
  "rele": false
}
```

## ⚙️ Configurações personalizáveis

```cpp
const char* ssid = "ESP32-CONTROLE";
const char* password = "12345678";

#define PIN_RELE 32

const unsigned long TEMPO_PULSO = 1500;
```

É possível alterar o nome da rede, senha, pino do relé e tempo de acionamento.

## 📡 Automação de longo alcance

Utilizando um ESP32 com suporte a antena externa, é possível melhorar o alcance da comunicação sem depender de infraestrutura de internet.

A distância alcançada depende de fatores como:

- Ganho da antena.
- Altura da instalação.
- Obstáculos físicos.
- Interferências eletromagnéticas.
- Capacidade de transmissão e recepção do celular.

## 💡 Possíveis aplicações

- Automação rural.
- Controle de portões.
- Sistemas de irrigação.
- Controle de iluminação.
- Acionamento de máquinas.
- Automação residencial.
- Projetos em locais sem internet.

## ⚠️ Observações

- Não ultrapasse a tensão de alimentação suportada pelo ESP32.
- Ajuste a saída do LM2596 antes de conectar a placa.
- Altere a senha padrão antes de utilizar o projeto em uma instalação definitiva.
- A API não possui autenticação individual.
- Utilize antenas compatíveis com 2,4 GHz e respeite os limites regulamentares de transmissão.

## 👨‍💻 Desenvolvedor

**LC SISTEMAS**

Projetos de eletrônica, programação, automação e IoT.

📷 Instagram: [@br.lcsistemas](https://www.instagram.com/br.lcsistemas/)

⭐ Gostou do projeto? Deixe uma estrela no repositório!
