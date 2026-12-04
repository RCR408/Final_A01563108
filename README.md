```markdown
# Sistema IoT de Pesaje en Tiempo Real (ESP32 + Flask + SQLite + MATLAB)

Proyecto de internet de las cosas en el que se configuraron 2 celdas de carga para poder medir el peso
ejercido a un adoquin de fibra de sotol, donde los datos son mandados a una base de datos de SQLite mediante el puerto 5003


## Archivos del Proyecto

* **`api.py`**: Servidor REST en Flask (`puerto 5003`). Crea automáticamente `bascula.db` con la tabla `lecturas` (`id`, `peso`, `timestamp`), imprime cada registro recibido en consola.
* **`bascula.db`**: Base de datos SQLite generada por `api.py` con el historial de mediciones y marca de tiempo UTC.
* **`esp32_bascula.ino`**: Firmware del ESP32. Se conecta a una red internet y mediante este manda al servidor los datos registrados por las celdas de carga cada 2 segundos, tambien se encarga de tarar los datos y calibrarlos.
* **`calibracion_hx711.ino`**: codigo para poder sacar el factor de calibracion para los sensores de carga.
* **`monitor_tiempo_real.m`**: Script en MATLAB que consulta `/lecturas`, `/promedio`, `/maximo` y `/minimo` con `webread()`, actualiza una gráfica con `animatedline` cada 2 segundos y muestra los tres indicadores en el título.

---

## Orden de Ejecución

### 1. Calibrar el Sensor (Opcional)

1. Sube `calibracion_hx711.ino` al ESP32 y abre el Monitor Serie a `115200` baudios sin peso encima.
2. Coloca un peso conocido y envía `+`, `++`, `-` o `--` hasta igualar la lectura real.
3. Copia el `Factor actual` a `factor_calibracion` en `esp32_bascula.ino`.

### 2. Levantar el Backend en GitHub Codespaces

1. Instala librerias:
```bash
pip install flask flask-cors

```


2. Inicia el servidor:
```bash
python api.py

```


3. En la pestaña **Ports** de VS Code, cambia la visibilidad del puerto **`5003`** a **Public** y copia la URL HTTPS generada.

### 3. Ejecutar el Firmware en el ESP32

1. En `esp32_bascula.ino`, configura `ssid`, `EAP_USERNAME`, `EAP_PASSWORD`, `factor_calibracion` y `serverUrl` (`https://<tu-codespace>-5003.app.github.dev/lecturas`).
2. Compila y carga el sketch al ESP32.

### 4. Graficar en Tiempo Real en MATLAB

1. Abre `monitor_tiempo_real.m` y asigna la URL del Codespace (sin `/lecturas` como con el `esp32_bascula.ino`) en `baseUrl`.
2. Ejecuta el script. 

---

## Endpoints Disponibles

| Método | Ruta | Función |
| --- | --- | --- |
| `POST` | `/lecturas` | Inserta una lectura (`{"peso": 12.50}`). |
| `GET` | `/lecturas` | Devuelve hasta 100 lecturas ordenadas por `id` descendente. |
| `GET` | `/lecturas/<id>` | Devuelve una lectura por `id`. |
| `PUT` | `/lecturas/<id>` | Actualiza el `peso` de un registro existente. |
| `DELETE` | `/lecturas/<id>` | Borra un registro por `id`. |
| `GET` | `/promedio` | Devuelve `promedio_peso` histórico. |
| `GET` | `/maximo` | Devuelve `peso_maximo` registrado. |
| `GET` | `/minimo` | Devuelve `peso_minimo` mayor a cero. |

```

```