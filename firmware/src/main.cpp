// LanzaPelotas — esqueleto de firmware.
// Todavía no controla hardware: se completa en la etapa 1 (ver docs/diseno.md §5).
#include <Arduino.h>

static const char *VERSION = "0.0.1";

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("LanzaPelotas firmware v%s\n", VERSION);
}

void loop() {
  delay(1000);
}
