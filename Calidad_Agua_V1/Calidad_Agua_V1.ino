#include <ESP8266WiFi.h>
// Definir el pin del sensor TDS
const int TDS_PIN = A0;

// Configurar el voltaje de referencia y el factor de conversión para el sensor TDS
const float VREF = 3.3;       // Voltaje de referencia del ESP8266
const float FACTOR = 0.5;     // Factor de conversión del sensor TDS (ajustar según el modelo)

// Configurar el valor límite en ppm para cada clasificación
const int LIMITE_BUENA = 50;
const int LIMITE_POTABLE = 300;
const int LIMITE_MEDIA = 600;
const int LIMITE_BAJA = 1000;

void setup() {
  Serial.begin(115200);
}

void loop() {
  // Leer el valor analógico del pin del sensor TDS
  int valorAnalogico = analogRead(TDS_PIN);

  // Convertir el valor analógico en voltaje
  float voltaje = valorAnalogico * (VREF / 1024.0);

  // Calcular el valor de TDS en ppm
  int tds = voltaje * FACTOR * 1000;

  // Imprimir el valor de TDS
  Serial.print("TDS: ");
  Serial.print(tds);
  Serial.println(" ppm");

  // Clasificar la calidad del agua en función del valor de TDS
  if (tds <= LIMITE_BUENA) {
    Serial.println("Calidad del agua: Ultrapura");
  } else if (tds <= LIMITE_POTABLE) {
    Serial.println("Calidad del agua: Buena (potable)");
  } else if (tds <= LIMITE_MEDIA) {
    Serial.println("Calidad del agua: Media");
  } else if (tds <= LIMITE_BAJA) {
    Serial.println("Calidad del agua: Baja");
  } else {
    Serial.println("Calidad del agua: No apta para consumo");
  }

  // Esperar 1 segundo antes de la siguiente lectura
  delay(1000);
}
