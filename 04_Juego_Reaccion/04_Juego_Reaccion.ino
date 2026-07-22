#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==========================================
// CONFIGURACIÓN DE PINES
// ==========================================
#define BTN_J1_PIN 32
#define BTN_J2_PIN 33
#define LED_VALID_PIN 25
#define LED_TRAP_PIN 26

// ==========================================
// CONFIGURACIÓN DE RED Y BD
// ==========================================
const char* ssid = "TU_SSID";
const char* password = "TU_PASSWORD";
const char* supabaseUrl = "https://TU_PROYECTO.supabase.co/rest/v1/";
const char* supabaseKey = "TU_SUPABASE_KEY";

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Variables volátiles para las interrupciones (ISR)
volatile bool j1_pressed = false;
volatile bool j2_pressed = false;
volatile unsigned long reaction_time_j1 = 0;
volatile unsigned long reaction_time_j2 = 0;

unsigned long start_time = 0;
bool game_active = false;

// Rutinas de interrupción (ISR)
void IRAM_ATTR isr_j1() {
  if (game_active && !j1_pressed && !j2_pressed) {
    reaction_time_j1 = millis() - start_time;
    j1_pressed = true;
  }
}

void IRAM_ATTR isr_j2() {
  if (game_active && !j2_pressed && !j1_pressed) {
    reaction_time_j2 = millis() - start_time;
    j2_pressed = true;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BTN_J1_PIN, INPUT_PULLUP);
  pinMode(BTN_J2_PIN, INPUT_PULLUP);
  pinMode(LED_VALID_PIN, OUTPUT);
  pinMode(LED_TRAP_PIN, OUTPUT);

  // Adjuntar interrupciones (FALLING porque usamos INPUT_PULLUP)
  attachInterrupt(digitalPinToInterrupt(BTN_J1_PIN), isr_j1, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTN_J2_PIN), isr_j2, FALLING);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.print("Iniciando...");
  
  conectarWiFi();
  
  lcd.clear();
  lcd.print("Listos para");
  lcd.setCursor(0, 1);
  lcd.print("jugar!");
  delay(2000);
}

void loop() {
  // Iniciar ronda
  j1_pressed = false;
  j2_pressed = false;
  
  lcd.clear();
  lcd.print("Preparados...");
  digitalWrite(LED_VALID_PIN, LOW);
  digitalWrite(LED_TRAP_PIN, LOW);
  
  // Espera aleatoria entre 2 y 5 segundos
  delay(random(2000, 5000));
  
  // 20% de probabilidad de luz trampa
  bool is_trap = (random(100) < 20);
  
  if (is_trap) {
    digitalWrite(LED_TRAP_PIN, HIGH);
    delay(500); // Tiempo que está encendida la trampa
    digitalWrite(LED_TRAP_PIN, LOW);
    // Verificar si alguien presionó
    if (j1_pressed || j2_pressed) {
        lcd.clear();
        lcd.print("Falsa alarma!");
        delay(2000);
    }
  } else {
    digitalWrite(LED_VALID_PIN, HIGH);
    start_time = millis();
    game_active = true;
    
    // Esperar respuesta
    while (!j1_pressed && !j2_pressed) {
      delay(1);
    }
    game_active = false;
    digitalWrite(LED_VALID_PIN, LOW);
    
    lcd.clear();
    if (j1_pressed) {
      lcd.print("J1 Gana: ");
      lcd.print(reaction_time_j1);
      lcd.print("ms");
      enviarRecord("J1", reaction_time_j1, true);
    } else if (j2_pressed) {
      lcd.print("J2 Gana: ");
      lcd.print(reaction_time_j2);
      lcd.print("ms");
      enviarRecord("J2", reaction_time_j2, true);
    }
    delay(3000);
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

void enviarRecord(String jugador, unsigned long tiempo, bool gana) {
  // Aquí se implementará el HTTP POST a Supabase en "reaction_scores"
  Serial.println("Guardando record de " + jugador + " en BD...");
}
