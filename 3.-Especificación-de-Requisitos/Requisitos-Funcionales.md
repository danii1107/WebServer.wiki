## 3.Requisitos Funcionales

- **3.1 Protocolo HTTP:** Soporte para las versiones HTTP/1.0 y HTTP/1.1.
  - **3.1.1 Verbos HTTP:** El servidor debe soportar al menos los verbos GET, POST, y OPTIONS.

- **3.2 Manejo de Conexiones:** Capacidad para abrir y cerrar conexiones, gestionar múltiples solicitudes concurrentes.

- **3.3 Parseo de Peticiones:** Interpretación correcta de las peticiones HTTP, extracción de la URI, método, y cuerpo de la petición.

- **3.4 Respuestas HTTP:** Generación de respuestas HTTP adecuadas, incluyendo códigos de estado y cabeceras.

- **3.5 Ejecución de Scripts:** Capacidad para ejecutar scripts CGI en Python o PHP, pasando los argumentos adecuados y devolviendo la salida al cliente.

- **3.6 Archivo de Configuración:** Utilización de un archivo 'server.conf' para configurar parámetros del servidor como el puerto de escucha, directorio raíz, máximo de clientes concurrentes, y firma del servidor.