# Proyecto 1: Sistema de Acceso y Gestión de Invitados

## Descripción
Un dispositivo inteligente de control de accesos perimetrales. Permite una administración dinámica y remota basada en la nube (Supabase).

## Componentes Necesarios
- Placa de desarrollo ESP32.
- Lector RFID-RC522.
- Módulo Relé de 1 canal (pestillo o led de simulación).
- Buzzer pasivo.
- Pantalla LCD I2C 16x2 (para feedback visual).
- Fuente de alimentación.

## Librerías Necesarias
- `WiFi.h` y `HTTPClient.h` / `WiFiClientSecure.h` para conexión.
- `SPI.h` y `MFRC522.h` para el módulo RFID.
- `Wire.h` y `LiquidCrystal_I2C.h` para la pantalla.

## Diagrama de Conexiones Básico (Pines configurables en código)
| Componente      | Pin ESP32 (Sugerido) |
|-----------------|----------------------|
| **RFID SDA/SS** | GPIO 5               |
| **RFID SCK**    | GPIO 18 (VSPI SCK)   |
| **RFID MOSI**   | GPIO 23 (VSPI MOSI)  |
| **RFID MISO**   | GPIO 19 (VSPI MISO)  |
| **RFID RST**    | GPIO 22              |
| **Relé IN**     | GPIO 26              |
| **Buzzer**      | GPIO 25              |
| **LCD SDA**     | GPIO 21 (I2C SDA)    |
| **LCD SCL**     | GPIO 22 (I2C SCL)*   |

*(Nota: En el código base hemos usado los default I2C de ESP32, es posible que se deba asignar RST de RFID a otro pin si hay conflicto con SCL, por ejemplo al pin 4)*.
