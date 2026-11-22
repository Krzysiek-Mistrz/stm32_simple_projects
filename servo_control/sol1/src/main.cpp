// Test serwa na Nucleo L476RG
// Sygnał serwa -> D9 (PC7), zasilanie serwa -> 5V, GND -> GND
#include <Arduino.h>
#include <Servo.h>

Servo serwo;
const int PIN_SERWA = D9;

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  serwo.attach(PIN_SERWA, 500, 2500);
  Serial.println("Start testu serwa");
}

void loop() {
  // Pozycje 0 -> 90 -> 180 -> 90
  const int pozycje[] = {0, 90, 180, 90};
  for (int kat : pozycje) {
    serwo.write(kat);
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    Serial.print("Kat: ");
    Serial.println(kat);
    delay(1000);
  }

  // plynny przejazd...
  for (int k = 0; k <= 180; k++) { serwo.write(k); delay(10); }
  for (int k = 180; k >= 0; k--) { serwo.write(k); delay(10); }
}
