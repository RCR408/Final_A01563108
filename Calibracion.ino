#include "HX711.h"

const int DT_PIN = 18;
const int SCK_PIN = 19;

HX711 scale;

// Valor inicial aproximado (lo irás ajustando en vivo desde el Monitor Serie)
float factor_calibracion = 15011.37;

void setup() {
  Serial.begin(115200);
  scale.begin(DT_PIN, SCK_PIN);
  scale.set_scale(factor_calibracion);
  scale.tare(); // Cero sin peso encima

  Serial.println("=== CALIBRACION RAPIDA HX711 ===");
  Serial.println("1. Deja la bascula vacia al iniciar.");
  Serial.println("2. Pon un objeto con peso conocido.");
  Serial.println("3. Envia comandos en el Monitor Serie (115200 baudios):");
  Serial.println("   +  sube el factor (+100)  |  ++ sube (+1000)");
  Serial.println("   -  baja el factor (-100)  |  -- baja (-1000)");
  Serial.println("   t  hacer tara (volver a cero)\n");
}

void loop() {
  scale.set_scale(factor_calibracion);

  Serial.print("Peso: ");
  Serial.print(scale.get_units(5), 2);
  Serial.print("  |  Factor actual: ");
  Serial.println(factor_calibracion, 1);

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "+")       factor_calibracion += 100;
    else if (cmd == "++") factor_calibracion += 1000;
    else if (cmd == "-")  factor_calibracion -= 100;
    else if (cmd == "--") factor_calibracion -= 1000;
    else if (cmd == "t")  { scale.tare(); Serial.println("-> Tara aplicada"); }
  }

  delay(500);
}