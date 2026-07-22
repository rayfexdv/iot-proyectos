# Proyecto 4: Juego de Reacción Colectivo

## Descripción
Plataforma de juego arcade multijugador basada en la velocidad de respuesta periférica frente a estímulos lumínicos verdaderos y falsos.

## Componentes Necesarios
- Microcontrolador ESP32 o ESP8266.
- Pulsadores mecánicos (tipo arcade).
- LEDs (para estímulos de validación y trampa).
- Resistencias de pull-down o pull-up (el ESP32 tiene internas, pero se recomiendan externas para arcade).
- Pantalla LCD I2C 16x2.
- Fuente de alimentación.

## Librerías Necesarias
- `WiFi.h` y `HTTPClient.h` / `WiFiClientSecure.h`.
- `Wire.h` y `LiquidCrystal_I2C.h`.

## Diagrama de Conexiones Básico
| Componente      | Pin ESP32 (Sugerido) |
|-----------------|----------------------|
| **Pulsador J1** | GPIO 32              |
| **Pulsador J2** | GPIO 33              |
| **LED Verdad**  | GPIO 25              |
| **LED Trampa**  | GPIO 26              |
| **LCD SDA**     | GPIO 21              |
| **LCD SCL**     | GPIO 22              |
