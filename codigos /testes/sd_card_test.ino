
#include <SPI.h>
#include <SD.h>

#define SD_CS   13
#define SD_SCK  18
#define SD_MISO 19
#define SD_MOSI 23

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("Inicializando cartao SD...");

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  if (!SD.begin(SD_CS, SPI, 1000000)) {
    Serial.println("Falha ao inicializar o SD!");
    return;
  }

  Serial.println("Cartao SD reconhecido!");

  File arquivo = SD.open("/teste.txt", FILE_APPEND);

  if (arquivo) {
    arquivo.println("Teste de gravacao funcionando!");
    arquivo.close();
    Serial.println("Arquivo gravado com sucesso!");
  } else {
    Serial.println("Erro ao abrir o arquivo!");
  }
}

void loop() {
}
