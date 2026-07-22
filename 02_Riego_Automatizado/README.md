# Proyecto 2: Sistema de Riego Automatizado Inteligente por Evapotranspiración

## Descripción
Estación de automatización agrícola/doméstica que evalúa necesidades biológicas en base a la humedad del suelo y controla una bomba de agua.

## Componentes Necesarios
- Placa de desarrollo ESP32.
- Sensor de humedad de suelo capacitivo.
- Módulo Relé de 1 canal.
- Minibomba sumergible de agua o electroválvula.
- Pantalla LCD I2C 16x2.
- Tuberías y fuente de alimentación.

## Librerías Necesarias
- `WiFi.h` y `HTTPClient.h` / `WiFiClientSecure.h`.
- `Wire.h` y `LiquidCrystal_I2C.h`.

## Diagrama de Conexiones Básico
| Componente       | Pin ESP32 (Sugerido) |
|------------------|----------------------|
| **Sensor (A0)**  | GPIO 34 (ADC1_CH6)   |
| **Relé IN**      | GPIO 26              |
| **LCD SDA**      | GPIO 21              |
| **LCD SCL**      | GPIO 22              |
