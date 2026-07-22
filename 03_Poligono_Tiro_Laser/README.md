# Proyecto 3: ESP32LaserRange (Polígono de Tiro Láser de Bajo Costo)

## Descripción
Un polígono de tiro virtual de alta precisión que utiliza visión computacional integrada en el ESP32-CAM para registrar impactos de láser.

## Componentes Necesarios
- Módulo ESP32-CAM (OV3660).
- Puntero láser o réplica de juguete acondicionada.
- Diana física o blanco impreso.
- Pantalla LCD I2C (Opcional, considerar limitación de pines en ESP32-CAM).
- Fuente de alimentación robusta (mínimo 2A) para evitar reinicios por consumo de cámara + Wi-Fi.

## Librerías Necesarias
- `WiFi.h` y `HTTPClient.h` / `WiFiClientSecure.h`.
- `esp_camera.h` (Librería nativa para ESP32-CAM).
- `Wire.h` y `LiquidCrystal_I2C.h` (Para la pantalla).

## Diagrama de Conexiones Básico
| Componente      | Pin ESP32-CAM (Sugerido) |
|-----------------|--------------------------|
| **Cámara OV3660**| Pines predefinidos internos |
| **LCD SDA**     | GPIO 14 (I2C SDA alternativo) |
| **LCD SCL**     | GPIO 15 (I2C SCL alternativo) |

> **Importante:** El ESP32-CAM tiene pocos pines libres. GPIO 1 y 3 se usan para TX/RX, GPIO 0 para flashear, y los pines de la SD están reservados si se usa la tarjeta. Hemos sugerido 14 y 15 para I2C asumiendo que no se usará la microSD de forma intensiva.
