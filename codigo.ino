#include <WiFi.h>
#include <WebServer.h>
#include <esp_wifi.h>

// ==========================================
// LC SISTEMAS - ESP32 WIFI CONTROL
// ==========================================

// CONFIGURACOES WIFI
const char* ssid = "ESP32-CONTROLE";
const char* password = "12345678";

// CONFIGURACOES RELE
#define PIN_RELE 32
#define RELE_ON HIGH
#define RELE_OFF LOW

const unsigned long TEMPO_PULSO = 1500;

WebServer server(80);

bool releAtivo = false;
unsigned long inicioPulso = 0;

// ==========================================
// PAGINA WEB
// ==========================================

const char pagina[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="pt-BR">

<head>

<meta charset="UTF-8">

<meta name="viewport"
      content="width=device-width, initial-scale=1.0">

<title>ESP32 Control</title>

<style>

* {
  box-sizing: border-box;
}

body {
  background: #101827;
  color: white;
  font-family: Arial, sans-serif;
  text-align: center;
  margin: 0;
  padding: 20px;
}

.card {
  background: #1e293b;
  border-radius: 18px;
  padding: 25px;
  margin: 20px auto;
  max-width: 420px;
}

h1 {
  font-size: 26px;
}

#sinal {
  font-size: 75px;
  font-weight: bold;
  color: #4ade80;
  margin: 20px 0;
}

#qualidade {
  font-size: 20px;
  font-weight: bold;
}

.barra {
  background: #334155;
  height: 25px;
  border-radius: 12px;
  overflow: hidden;
  margin: 20px 0;
}

#nivel {
  height: 100%;
  width: 0%;
  background: #4ade80;
  transition: width 0.3s;
}

button {
  background: #2563eb;
  color: white;
  border: none;
  padding: 22px;
  width: 100%;
  font-size: 20px;
  font-weight: bold;
  border-radius: 12px;
  cursor: pointer;
}

button:active {
  transform: scale(0.98);
}

button:disabled {
  background: #64748b;
}

small {
  color: #94a3b8;
}

#estado {
  font-weight: bold;
}

footer {
  color: #94a3b8;
  font-size: 12px;
  margin-top: 30px;
}

</style>

</head>

<body>

<h1>ESP32 CONTROL</h1>

<div class="card">

  <small>INTENSIDADE DO SINAL WI-FI</small>

  <div id="sinal">0%</div>

  <div class="barra">
    <div id="nivel"></div>
  </div>

  <p id="qualidade">Aguardando...</p>

  <small>Atualização a cada 500 ms</small>

  <p>
    Dispositivos conectados:
    <span id="clientes">0</span>
  </p>

</div>

<div class="card">

  <p>
    Estado do relé:
    <span id="estado">Desligado</span>
  </p>

  <button id="botao" onclick="acionar()" disabled>
    ACIONAR RELÉ
  </button>

  <p>
    <small>Pulso de 1,5 segundo</small>
  </p>

</div>

<footer>
  LC SISTEMAS | ESP32 | 192.168.4.1
</footer>

<script>

let enviando = false;

// ==========================================
// ATUALIZAR INFORMACOES
// ==========================================

async function atualizar() {

  try {

    const resposta = await fetch('/status', {
      cache: 'no-store'
    });

    if (!resposta.ok) {
      throw new Error('Falha na comunicação');
    }

    const dados = await resposta.json();

    document.getElementById('clientes')
      .innerText = dados.clientes;

    document.getElementById('estado')
      .innerText = dados.rele
        ? 'Ligado'
        : 'Desligado';

    document.getElementById('estado')
      .style.color = dados.rele
        ? '#4ade80'
        : '#94a3b8';

    document.getElementById('botao')
      .disabled = dados.rele || enviando;

    document.getElementById('botao')
      .innerText = dados.rele
        ? 'RELÉ ACIONADO...'
        : 'ACIONAR RELÉ';

    if (dados.sinal === null) {

      document.getElementById('sinal')
        .innerText = '--%';

      document.getElementById('qualidade')
        .innerText = 'Sinal indisponível';

      document.getElementById('nivel')
        .style.width = '0%';

      return;
    }

    const porcentagem = dados.sinal;

    let qualidade;
    let cor;

    if (porcentagem >= 90) {

      qualidade = 'Sinal excelente';
      cor = '#4ade80';

    } else if (porcentagem >= 70) {

      qualidade = 'Sinal bom';
      cor = '#22c55e';

    } else if (porcentagem >= 50) {

      qualidade = 'Sinal regular';
      cor = '#facc15';

    } else if (porcentagem >= 30) {

      qualidade = 'Sinal fraco';
      cor = '#fb923c';

    } else {

      qualidade = 'Sinal muito fraco';
      cor = '#ef4444';

    }

    document.getElementById('sinal')
      .innerText = porcentagem + '%';

    document.getElementById('sinal')
      .style.color = cor;

    document.getElementById('qualidade')
      .innerText = qualidade;

    document.getElementById('qualidade')
      .style.color = cor;

    document.getElementById('nivel')
      .style.width = porcentagem + '%';

    document.getElementById('nivel')
      .style.background = cor;

  } catch (erro) {

    document.getElementById('sinal')
      .innerText = '--%';

    document.getElementById('sinal')
      .style.color = '#ef4444';

    document.getElementById('qualidade')
      .innerText = 'Conexão perdida';

    document.getElementById('qualidade')
      .style.color = '#ef4444';

    document.getElementById('nivel')
      .style.width = '0%';

    document.getElementById('estado')
      .innerText = 'Desconhecido';

    document.getElementById('botao')
      .disabled = true;

  }
}

// ==========================================
// ACIONAR RELE
// ==========================================

async function acionar() {

  if (enviando) return;

  enviando = true;

  document.getElementById('botao')
    .disabled = true;

  try {

    const resposta = await fetch('/acionar', {
      method: 'POST'
    });

    if (!resposta.ok) {
      throw new Error('Relé ocupado ou indisponível');
    }

  } catch (erro) {

    console.log(erro);

  } finally {

    enviando = false;

    await atualizar();

  }
}

// ==========================================
// MONITORAMENTO A CADA 500 MS
// ==========================================

async function monitorar() {

  await atualizar();

  setTimeout(monitorar, 500);

}

monitorar();

</script>

</body>

</html>

)rawliteral";

// ==========================================
// OBTER SINAL WIFI EM PORCENTAGEM
// ==========================================

int obterSinal() {

  wifi_sta_list_t lista = {};

  esp_err_t resultado =
    esp_wifi_ap_get_sta_list(&lista);

  if (resultado == ESP_OK && lista.num > 0) {

    int rssi = lista.sta[0].rssi;

    // -100 dBm = 0%
    // -50 dBm  = 100%

    int porcentagem = (rssi + 100) * 2;

    porcentagem = constrain(
      porcentagem,
      0,
      100
    );

    return porcentagem;

  }

  return -1;

}

// ==========================================
// ROTA PRINCIPAL
// ==========================================

void handleRoot() {

  server.send_P(
    200,
    "text/html; charset=utf-8",
    pagina
  );

}

// ==========================================
// ROTA STATUS
// ==========================================

void handleStatus() {

  int sinal = obterSinal();

  String json = "{";

  json += "\"sinal\":";

  if (sinal == -1) {

    json += "null";

  } else {

    json += String(sinal);

  }

  json += ",\"clientes\":";

  json += String(
    WiFi.softAPgetStationNum()
  );

  json += ",\"rele\":";

  json += releAtivo ? "true" : "false";

  json += "}";

  server.sendHeader(
    "Cache-Control",
    "no-store"
  );

  server.send(
    200,
    "application/json",
    json
  );

}

// ==========================================
// ROTA ACIONAR RELE
// ==========================================

void handleAcionar() {

  if (releAtivo) {

    server.send(
      409,
      "application/json",
      "{\"status\":\"ocupado\"}"
    );

    return;

  }

  digitalWrite(PIN_RELE, RELE_ON);

  releAtivo = true;

  inicioPulso = millis();

  Serial.println("RELE LIGADO");

  server.send(
    200,
    "application/json",
    "{\"status\":\"acionado\"}"
  );

}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // Inicializa rele desligado

  digitalWrite(PIN_RELE, RELE_OFF);

  pinMode(PIN_RELE, OUTPUT);

  digitalWrite(PIN_RELE, RELE_OFF);

  // Configura ESP32 como ponto de acesso

  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(ssid, password)) {

    Serial.println("ERRO AO CRIAR REDE WIFI");

    return;

  }

  Serial.println();
  Serial.println("=========================");
  Serial.println("LC SISTEMAS");
  Serial.println("ESP32 WIFI CONTROL");
  Serial.println("=========================");

  Serial.print("Rede: ");
  Serial.println(ssid);

  Serial.print("Senha: ");
  Serial.println(password);

  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  // Configura rotas HTTP

  server.on("/", HTTP_GET, handleRoot);

  server.on("/status", HTTP_GET, handleStatus);

  server.on("/acionar", HTTP_POST, handleAcionar);

  server.begin();

  Serial.println("SERVIDOR INICIADO");

}

// ==========================================
// LOOP
// ==========================================

void loop() {

  // Desliga rele apos 1,5 segundo

  if (releAtivo &&
      millis() - inicioPulso >= TEMPO_PULSO) {

    digitalWrite(PIN_RELE, RELE_OFF);

    releAtivo = false;

    Serial.println("RELE DESLIGADO");

  }

  server.handleClient();

}
