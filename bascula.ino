#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "esp_eap_client.h"
#include "HX711.h"

// --- CREDENCIALES DE WI-FI (WPA2-ENTERPRISE) ---
const char* ssid = "";
#define EAP_USERNAME "";
#define EAP_PASSWORD "";

// --- URL PÚBLICA DE TU CODESPACE ---
const char* serverUrl = "https://TU-URL-DE-CODESPACES-5003.app.github.dev/lecturas";

// --- PINES HX711 ---
const int DT_PIN = 18;
const int SCK_PIN = 19;

HX711 scale;

// --- TU FACTOR CALIBRADO ---
float factor_calibracion = 15011.37; // Reemplaza con tu factor real

void conectarWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.printf("\nConectando a red WPA2-Enterprise: %s\n", ssid);

  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);

  // Configurar credenciales EAP (PEAP / MSCHAPv2)
  esp_eap_client_set_identity((uint8_t*)EAP_USERNAME, strlen(EAP_USERNAME));
  esp_eap_client_set_username((uint8_t*)EAP_USERNAME, strlen(EAP_USERNAME));
  esp_eap_client_set_password((uint8_t*)EAP_PASSWORD, strlen(EAP_PASSWORD));

  // Habilitar el modo Enterprise en ESP32 Core v3.x
  esp_wifi_sta_enterprise_enable();

  WiFi.begin(ssid);

  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 40) {
    delay(500);
    Serial.print(".");
    intentos++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n¡Wi-Fi conectado exitosamente!");
    Serial.print("Dirección IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFallo al conectar. Reintentará en el próximo ciclo...");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  conectarWiFi();

  scale.begin(DT_PIN, SCK_PIN);
  scale.set_scale(factor_calibracion);
  scale.tare();
  Serial.println("Báscula tarada y lista.");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Conexión perdida. Intentando reconectar...");
    conectarWiFi();
    delay(2000);
    return;
  }

  if (scale.is_ready()) {
    float peso = scale.get_units(5);
    if (abs(peso) < 0.02) peso = 0.0;

    WiFiClientSecure *client = new WiFiClientSecure;
    if (client) {
      client->setInsecure();
      client->setHandshakeTimeout(30);

      HTTPClient http;
      http.setReuse(false);

      if (http.begin(*client, serverUrl)) {
        http.addHeader("Content-Type", "application/json");
        String jsonPayload = "{\"peso\":" + String(peso, 2) + "}";

        int httpCode = http.POST(jsonPayload);
        if (httpCode > 0) {
          Serial.printf("POST OK (%d) -> %s\n", httpCode, http.getString().c_str());
        } else {
          Serial.printf("Error HTTP (%d): %s\n", httpCode, http.errorToString(httpCode).c_str());
        }
        http.end();
      }
      delete client;
    }
  }

  delay(2000);
}