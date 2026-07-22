# Proyecto 5: Juego Audiorítmico de Flechas y Sincronización Musical

## Descripción
Consola de juego interactivo donde el usuario valida secuencias direccionales en perfecta sincronía.

## Componentes Necesarios
- Placa ESP32.
- Pantalla (Se utilizará base de `LiquidCrystal_I2C` para homologar pines, ampliable a OLED 1.3/TFT).
- Joystick analógico de 2 ejes.
- Buzzer piezoeléctrico.

## Librerías Necesarias
- `WiFi.h` y `HTTPClient.h` / `WiFiClientSecure.h`.
- `Wire.h` y `LiquidCrystal_I2C.h`.
- (Opcionalmente `Adafruit_GFX.h` y `Adafruit_SSD1306.h` si se migra a OLED).

## Diagrama de Conexiones Básico
| Componente      | Pin ESP32 (Sugerido) |
|-----------------|----------------------|
| **Buzzer**      | GPIO 25              |
| **Joy VRX (X)** | GPIO 32 (ADC1_CH4)   |
| **Joy VRY (Y)** | GPIO 33 (ADC1_CH5)   |
| **Joy SW**      | GPIO 34 (Opcional)   |
| **LCD SDA**     | GPIO 21              |
| **LCD SCL**     | GPIO 22              |
