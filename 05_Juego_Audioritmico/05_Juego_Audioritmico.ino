#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==========================================
// CONFIGURACIÓN DE PINES
// ==========================================
#define JOY_X_PIN 32
#define JOY_Y_PIN 33
#define BUZZER_PIN 25

// ==========================================
// CONFIGURACIÓN DE UMBRALES JOYSTICK
// ==========================================
const int CENTER_VAL = 2048; // ADC es de 12-bits (0-4095)
const int DEAD_ZONE = 500;
const int THRESHOLD_HIGH = CENTER_VAL + DEAD_ZONE;
const int THRESHOLD_LOW = CENTER_VAL - DEAD_ZONE;

// ==========================================
// CONFIGURACIÓN DE RED Y BD
// ==========================================
const char* ssid = "TU_SSID";
const char* password = "TU_PASSWORD";
const char* supabaseUrl = "https://TU_PROYECTO.supabase.co/rest/v1/";
const char* supabaseKey = "TU_SUPABASE_KEY";

LiquidCrystal_I2C lcd(0x27, 16, 2);

int score = 0;
int combo = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.print("Iniciando...");
  
  conectarWiFi();
  
  lcd.clear();
  lcd.print("Juego Listo!");
  delay(2000);
}

void loop() {
  // Generar un objetivo (0: Arriba, 1: Abajo, 2: Izquierda, 3: Derecha)
  int target = random(0, 4);
  
  lcd.clear();
  lcd.print("Flecha: ");
  switch(target) {
    case 0: lcd.print("ARRIBA"); break;
    case 1: lcd.print("ABAJO"); break;
    case 2: lcd.print("IZQ"); break;
    case 3: lcd.print("DER"); break;
  }
  
  // Reproducir tono para el objetivo (frecuencias base)
  int freq = 500 + (target * 100);
  tone(BUZZER_PIN, freq, 200);
  
  // Leer entrada durante 1 segundo
  unsigned long start = millis();
  int input = -1; // -1 significa no leido o centrado
  
  while (millis() - start < 1500) {
    int xVal = analogRead(JOY_X_PIN);
    int yVal = analogRead(JOY_Y_PIN);
    
    if (yVal > THRESHOLD_HIGH) input = 0; // Arriba (Depende de orientación del joystick)
    else if (yVal < THRESHOLD_LOW) input = 1; // Abajo
    else if (xVal < THRESHOLD_LOW) input = 2; // Izquierda
    else if (xVal > THRESHOLD_HIGH) input = 3; // Derecha
    
    if (input != -1) break; // Salió de la zona muerta
    delay(10);
  }
  
  lcd.setCursor(0, 1);
  if (input == target) {
    score += 10;
    combo++;
    lcd.print("¡PERFECTO! " + String(combo) + "x");
    tone(BUZZER_PIN, 1000, 100);
  } else if (input == -1) {
    combo = 0;
    lcd.print("¡TIEMPO!      ");
    tone(BUZZER_PIN, 200, 300);
  } else {
    combo = 0;
    lcd.print("¡FALLASTE!    ");
    tone(BUZZER_PIN, 100, 500);
  }
  
  delay(1000); // Pausa entre notas
  
  // Condición de fin de juego de ejemplo
  if (score > 100) { // Tras 10 aciertos
    lcd.clear();
    lcd.print("¡GANASTE!");
    lcd.setCursor(0, 1);
    lcd.print("Pts: " + String(score));
    enviarScore("Player1", score, combo);
    delay(5000);
    score = 0;
    combo = 0;
  }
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

void enviarScore(String player, int total_score, int max_combo) {
  // Aquí se implementará el HTTP POST a Supabase en "rhythm_scores"
  Serial.println("Guardando puntos en BD...");
}
