# Taller de Proyectos IoT con ESP32

Este repositorio contiene 5 proyectos de Internet de las Cosas (IoT) basados en microcontroladores ESP32, con persistencia de datos en la nube (Supabase) y orientados a diferentes áreas de la electrónica y la programación estructurada.

## Entorno de Monitoreo y Capa de Visualización General (Clase 6)

Como cierre transversal y de alto impacto visual del taller, se implementará un entorno unificado de analítica de datos. Todos los proyectos desarrollados reportarán sus estados a **Supabase** de forma nativa. Posteriormente, se estructurará un sitio web de control asistido por herramientas dinámicas de visualización como **Google IA Studio**.

Esta integración permitirá plasmar en pantallas externas paneles interactivos accesibles por la comunidad del instituto, tales como:
- **Tablas de posiciones** y líderes históricos en tiempo real (Rankings) para los juegos desarrollados.
- **Métricas** del volumen de accesos por hora y franjas de vulnerabilidad de seguridad.
- **Gráficos analíticos predictivos** de consumo de agua según curvas de humedad del suelo.

## Matriz Comparativa de Proyectos

| Proyecto | Complejidad de Hardware | Enfoque Principal | Tipo de Datos en Supabase |
| :--- | :--- | :--- | :--- |
| **Sistema de Acceso RFID** | Media (Bus SPI) | Domótica y Seguridad | Logs de Auditoría / ID de Tarjetas |
| **Riego Inteligente** | Baja (Lectura Analógica) | Automatización / Ecología | Telemetría Ambiental (Humedad/Tiempo) |
| **ESP32LaserRange** | Alta (Visión por Computación) | Matemática Aplicada / Gaming | Configuraciones de Calibración / Puntajes |
| **Juego de Reacción** | Baja (Digital I/O) | Lógica de Tiempos Críticos | Tabla de Clasificación (Leaderboard) |
| **Juego Audiorítmico** | Media-Alta (HMI Interfaz) | Multimedia Embebida | Historial de Partidas / Eficiencia |
