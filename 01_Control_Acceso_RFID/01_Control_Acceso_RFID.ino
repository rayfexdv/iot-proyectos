#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==========================================
// CONFIGURACIÓN DE PINES
// ==========================================
#define RFID_SS_PIN 5
#define RFID_RST_PIN 4  // Movido al 4 para no chocar con SCL(22)
#define RELAY_PIN 26
#define BUZZER_PIN 25

// ==========================================
// CONFIGURACIÓN DE RED Y BD
// ==========================================
const char* ssid = "TU_SSID";
const char* password = "TU_PASSWORD";
const char* supabaseUrl = "https://TU_PROYECTO.supabase.co/rest/v1/";
const char* supabaseKey = "TU_SUPABASE_KEY";

// ==========================================
// OBJETOS GLOBALES
// ==========================================
MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  Wire.begin(); 
  lcd.init();
  lcd.backlight();
  lcd.print("Iniciando...");

  SPI.begin();
  mfrc522.PCD_Init();
  
  conectarWiFi();
  
  lcd.clear();
  lcd.print("Listo!");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  
  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uid += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    uid += String(mfrc522.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  
  Serial.println("Tarjeta: " + uid);
  lcd.clear();
  lcd.print("ID: " + uid);
  
  if (validarAcceso(uid)) {
    concederAcceso();
    registrarAcceso(uid, true);
  } else {
    denegarAcceso();
    registrarAcceso(uid, false);
  }
  
  delay(2000);
  lcd.clear();
  lcd.print("Listo!");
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

bool validarAcceso(String uid) {
  // Aquí se implementará el HTTP GET a Supabase validando "is_active"
  Serial.println("Validando acceso en BD...");
  // Retorno simulado:
  return true; 
}

void registrarAcceso(String uid, bool concedido) {
  // Aquí se implementará el HTTP POST a Supabase en "access_logs"
  Serial.println("Registrando log en BD...");
}

void concederAcceso() {
  Serial.println("Acceso Concedido");
  lcd.setCursor(0, 1);
  lcd.print("Acceso Concedido");
  digitalWrite(RELAY_PIN, HIGH);
  tone(BUZZER_PIN, 1000, 500);
  delay(2000);
  digitalWrite(RELAY_PIN, LOW);
}

void denegarAcceso() {
  Serial.println("Acceso Denegado");
  lcd.setCursor(0, 1);
  lcd.print("Acceso Denegado ");
  tone(BUZZER_PIN, 500, 1000);
}
