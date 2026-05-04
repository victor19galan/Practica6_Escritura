📡 README
✍️ Escritura en tarjetas RFID/NFC (ESP32 + RC522)

Este proyecto permite escribir datos en la memoria de tarjetas MIFARE Classic usando un RC522 con ESP32.

🔧 Funcionalidad
Detección de tarjeta
Autenticación con clave
Escritura en bloques de memoria
Verificación mediante lectura

Ejemplo:

Escritura correcta en bloque 4
Contenido: Hola ESP32
🔍 Notas
Solo compatible con MIFARE Classic
No escribir en bloques de seguridad (0, 3, 7, …)
Máximo 16 bytes por bloque
🚀 Uso
Subir código
Abrir monitor serie
Acercar tarjeta
Se escribe y verifica automáticamente
