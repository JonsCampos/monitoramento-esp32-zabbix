#include "DHT.h"                      // Biblioteca do sensor DHT
#include <Wire.h>                    // Comunicação I2C
#include <LiquidCrystal_I2C.h>       // Biblioteca do LCD I2C
#include <WiFi.h>                    // Biblioteca para conexão Wi-Fi

// --- Configurações do DHT ---
#define DHTPIN 4                     // Pino conectado ao sensor DHT
#define DHTTYPE DHT22                // Define o tipo de sensor (DHT22)
DHT dht(DHTPIN, DHTTYPE);           // Inicializa o sensor

// --- Configurações do LCD I2C ---
#define col 16                       // Número de colunas do LCD
#define lin 2                        // Número de linhas do LCD
#define ende 0x27                    // Endereço I2C do LCD
LiquidCrystal_I2C lcd(ende, col, lin); // Inicializa o LCD I2C

// --- Configurações da rede Wi-Fi ---
const char* ssid = "NOME_DA_REDE";    // Nome da rede Wi-Fi
const char* password = "SENHA_DA_REDE";    // Senha da rede Wi-Fi

// --- Configurações do Zabbix ---
const char* zabbix_server = "IP_DO_SERVIDOR_ZABBIX";  // IP do servidor Zabbix
const int zabbix_port = 10051;                // Porta padrão do Zabbix
const char* host = "esp32";                   // Nome do host no Zabbix (deve ser idêntico ao configurado no servidor)

// --- Variáveis de tempo ---
unsigned long tempoAtual = 0;
unsigned long ultimoLCD = 0;
unsigned long ultimoEnvio = 0;

const unsigned long intervaloLCD = 1000;       // Intervalo para atualizar o LCD (1 segundo)
const unsigned long intervaloEnvio = 5000;     // Intervalo para envio ao Zabbix (5 segundos)

// --- Variáveis para armazenar leituras ---
float temperatura = 0.0;
float umidade = 0.0;

void setup() {
  Serial.begin(115200);          // Inicializa comunicação serial
  dht.begin();                   // Inicializa o sensor DHT
  lcd.init();                    // Inicializa o LCD
  lcd.backlight();              // Liga a luz de fundo do LCD
  lcd.clear();                  // Limpa o display

  // --- Conexão com Wi-Fi ---
  WiFi.begin(ssid, password);   // Inicia conexão com Wi-Fi
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Conectando ao Wi-Fi...");
    delay(1000);
  }

  Serial.println("Conectado ao Wi-Fi");
  Serial.println(WiFi.localIP()); // Exibe IP local atribuído ao ESP32
}

void loop() {
  tempoAtual = millis(); // Atualiza o tempo atual

  // --- Atualização do LCD a cada 1 segundo ---
  if (tempoAtual - ultimoLCD >= intervaloLCD) {
    ultimoLCD = tempoAtual;

    // Lê temperatura e umidade
    float novaTemp = dht.readTemperature();
    float novaUmi = dht.readHumidity();

    // Verifica se leituras são válidas
    if (!isnan(novaTemp) && !isnan(novaUmi)) {
      temperatura = novaTemp;
      umidade = novaUmi;
    } else {
      Serial.println("Falha ao ler DHT");
    }

    // Exibe dados no LCD
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperatura, 1); // 1 casa decimal
    lcd.print(char(223));      // Símbolo de grau
    lcd.print("C   ");         // Espaço extra para limpar

    lcd.setCursor(0, 1);
    lcd.print("Umi: ");
    lcd.print(umidade, 1);
    lcd.print("%   ");
  }

  // --- Envio de dados ao Zabbix a cada 5 segundos ---
  if (tempoAtual - ultimoEnvio >= intervaloEnvio) {
    ultimoEnvio = tempoAtual;

    enviarParaZabbix("temperatura", temperatura);
    enviarParaZabbix("umidade", umidade);

    Serial.println("Dados enviados para o Zabbix via socket TCP");
  }
}

// --- Função que envia uma chave/valor ao servidor Zabbix via socket TCP ---
void enviarParaZabbix(const char* chave, float valor) {
  WiFiClient client;

  // Tenta conectar ao servidor Zabbix
  if (!client.connect(zabbix_server, zabbix_port)) {
    Serial.println("Erro ao conectar ao Zabbix");
    return;
  }

  // Monta o payload JSON conforme protocolo Zabbix
  String json = "{\"request\":\"sender data\",\"data\":[{\"host\":\"" + String(host) +
                "\",\"key\":\"" + String(chave) + "\",\"value\":\"" + String(valor) + "\"}]}";

  // Cabeçalho fixo do protocolo Zabbix
  const char header[] = { 'Z', 'B', 'X', 'D', 0x01 };

  // Calcula o tamanho do JSON em 8 bytes (little-endian)
  uint64_t tamanho = json.length();
  uint8_t len_bytes[8];
  for (int i = 0; i < 8; i++) {
    len_bytes[i] = (tamanho >> (i * 8)) & 0xFF;
  }

  // Envia cabeçalho, tamanho e dados
  client.write((const uint8_t*)header, 5);
  client.write(len_bytes, 8);
  client.print(json);

  // Lê e exibe a resposta do servidor (opcional)
  delay(500);
  while (client.available()) {
    Serial.write(client.read());
  }

  client.stop(); // Encerra conexão com o servidor
}
