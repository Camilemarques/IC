
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <DHT.h>
#include <RTClib.h>

//DHT22
#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

//RTC
RTC_DS3231 rtc;

//CARTAO SD
#define SD_CS   13
#define SD_SCK  18
#define SD_MISO 19
#define SD_MOSI 23

SPIClass spiSD(VSPI);

//INTERVALO
const unsigned long intervalo = 5000;
unsigned long ultimaLeitura = 0;

bool sdFuncionando = false;
bool rtcFuncionando = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando sistema...");

  dht.begin();

  Wire.begin(21, 22);

  if (rtc.begin()) {
    rtcFuncionando = true;
    Serial.println("RTC reconhecido!");

    if (rtc.lostPower()) {
      Serial.println("RTC perdeu a hora. Ajustando para horario de compilacao.");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  } else {
    Serial.println("Falha ao reconhecer RTC!");
  }

  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  if (SD.begin(SD_CS, spiSD, 1000000)) {
    sdFuncionando = true;
    Serial.println("Cartao SD reconhecido!");

    if (!SD.exists("/dados.csv")) {
      File arquivo = SD.open("/dados.csv", FILE_WRITE);

      if (arquivo) {
        arquivo.println("Data,Hora,Temperatura_C,Umidade_%");
        arquivo.close();
        Serial.println("Arquivo CSV criado!");
      }
    }
  } else {
    Serial.println("Falha ao inicializar o SD!");
  }

  Serial.println("Sistema pronto!");
  Serial.println("----------------------------");
}

void loop() {
  if (millis() - ultimaLeitura >= intervalo) {
    ultimaLeitura = millis();

    // Ler sensor
    float temperatura = dht.readTemperature();
    float umidade = dht.readHumidity();

    // Verificar leitura
    if (isnan(temperatura) || isnan(umidade)) {
      Serial.println("Erro na leitura do DHT22!");
      return;
    }

    // Obter data e hora
    String data = "Sem data";
    String hora = "Sem hora";

    if (rtcFuncionando) {
      DateTime agora = rtc.now();

      char dataBuffer[11];
      char horaBuffer[9];

      snprintf(dataBuffer, sizeof(dataBuffer), "%02d/%02d/%04d",
              agora.day(), agora.month(), agora.year());

      snprintf(horaBuffer, sizeof(horaBuffer), "%02d:%02d:%02d",
              agora.hour(), agora.minute(), agora.second());

      data = dataBuffer;
      hora = horaBuffer;
    }

    // Exibir no Serial Monitor
    Serial.print("Data: ");
    Serial.print(data);
    Serial.print(" | Hora: ");
    Serial.print(hora);
    Serial.print(" | Temperatura: ");
    Serial.print(temperatura);
    Serial.print(" C | Umidade: ");
    Serial.print(umidade);
    Serial.println(" %");

    // Salvar no SD
    if (sdFuncionando) {
      File arquivo = SD.open("/dados.csv", FILE_APPEND);

      if (arquivo) {
        arquivo.print(data);
        arquivo.print(",");
        arquivo.print(hora);
        arquivo.print(",");
        arquivo.print(temperatura);
        arquivo.print(",");
        arquivo.println(umidade);
        arquivo.close();

        Serial.println("Dados gravados no SD!");
      } else {
        Serial.println("Erro ao abrir dados.csv!");
      }
    }

    Serial.println("----------------------------");
  }
}
