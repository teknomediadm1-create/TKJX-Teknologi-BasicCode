#include <DHT.h>
#include <MD_Parola.h>
#include <MD_MAX72XX.h>
#include <SPI.h>

// ====== SETTING DHT ======
#define DHTPIN 2
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ====== SETTING BUZZER ======
#define BUZZER 3

// ====== SETTING LED MATRIX ======
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 3   // 24x8 = 3 modul
#define CS_PIN 10

MD_Parola matrix = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// ====== BATAS SUHU ======
float batasSuhu = 30.0; // bisa diubah

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(BUZZER, OUTPUT);

  matrix.begin();
  matrix.setIntensity(5);
  matrix.displayClear();
}

void loop() {
  float suhu = dht.readTemperature();

  if (isnan(suhu)) {
    Serial.println("Gagal membaca DHT22");
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.println(" °C");

  if (suhu >= batasSuhu) {
    // LED Matrix nyala
    matrix.displayText(
      "SUHU PANAS!",
      PA_CENTER,
      100,
      0,
      PA_SCROLL_LEFT,
      PA_SCROLL_LEFT
    );

    // Buzzer bunyi
    digitalWrite(BUZZER, HIGH);
  } else {
    // Matikan semua
    matrix.displayClear();
    digitalWrite(BUZZER, LOW);
  }

  matrix.displayAnimate();
  delay(500);
}
