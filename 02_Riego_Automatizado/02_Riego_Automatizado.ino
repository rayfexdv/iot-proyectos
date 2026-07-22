#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==========================================
// CONFIGURACIÓN DE PINES
// ==========================================
#define SENSOR_PIN 34 // ADC1_CH6
#define RELAY_PIN 26

// ==========================================
// CONFIGURACIÓN DE UMBRALES
// ==========================================
// IMPORTANTE: Calibrar estos valores según el sensor
const int DRY_VALUE = 4095; 
const int WET_VALUE = 1500;
const int MOISTURE_THRESHOLD = 30; // Regar si < 30%
const int PUMP_TIME_MS = 5000;     // Tiempo de riego en ms

// ==========================================
// CONFIGURACIÓN DE RED Y BD
// ==========================================
const char* ssid = "TU_SSID";
const char* password = "TU_PASSWORD";
const char* supabaseUrl = "https://TU_PROYECTO.supabase.co/rest/v1/";
const char* supabaseKey = "TU_SUPABASE_KEY";

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Bomba apagada

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.print("Iniciando riego");
  
  conectarWiFi();
  
  lcd.clear();
}

void loop() {
  int rawValue = analogRead(SENSOR_PIN);
  int moisturePercent = map(rawValue, DRY_VALUE, WET_VALUE, 0, 100);
  
  // Limitar porcentajes
  if(moisturePercent > 100) moisturePercent = 100;
  if(moisturePercent < 0) moisturePercent = 0;

  Serial.println("Humedad: " + String(moisturePercent) + "%");
  
  lcd.setCursor(0, 0);
  lcd.print("Humedad: " + String(moisturePercent) + "%   ");

  if (moisturePercent < MOISTURE_THRESHOLD) {
    lcd.setCursor(0, 1);
    lcd.print("Regando...      ");
    regar(moisturePercent);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Suelo OK        ");
  }

  // Esperar antes de la siguiente lectura (ej. 1 minuto)
  delay(60000); 
}

void conectarWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Conectando WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado");
}

void regar(int initialMoisture) {
  Serial.println("Activando bomba...");
  digitalWrite(RELAY_PIN, HIGH);
  delay(PUMP_TIME_MS);
  digitalWrite(RELAY_PIN, LOW);
  Serial.println("Bomba apagada.");
  
  enviarTelemetria(initialMoisture, PUMP_TIME_MS / 1000);
}

void enviarTelemetria(int moisture, int duration_sec) {
  // Aquí se implementará el HTTP POST a Supabase en "irrigation_logs"
  Serial.println("Enviando registro a BD...");
}
