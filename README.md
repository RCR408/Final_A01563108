```markdown
# Sistema IoT de Pesaje en Tiempo Real (ESP32 + Flask + SQLite + MATLAB)

Proyecto de Internet de las Cosas (IoT) que captura lecturas de peso mediante una celda de carga con módulo HX711 y un ESP32 conectado a red WPA2-Enterprise (`Tec`), envía los datos vía HTTPS POST hacia una API REST en Flask alojada en GitHub Codespaces con persistencia en SQLite (`bascula.db`), y visualiza los datos e indicadores estadísticos en tiempo real desde MATLAB.

---

## Arquitectura del Sistema

```text
[Celda de Carga + HX711]
       │ (Señal digital DT/SCK)
       ▼
    [ESP32 / Red WPA2-Enterprise "Tec"] ──(HTTPS POST JSON)──► [API Flask en Codespaces :5003] ──► [SQLite: bascula.db]
                                                                               │
                                                                    (HTTPS GET JSON)
                                                                               ▼
                                                              [Cliente MATLAB en Tiempo Real]

```

---

## Archivos del Proyecto

* **`api.py`**: Servidor REST en Flask (`puerto 5003`) con CORS habilitado. Crea automáticamente `bascula.db` con la tabla `lecturas` (`id`, `peso`, `timestamp`), imprime cada registro recibido en consola y expone rutas CRUD y estadísticas.
* **`bascula.db`**: Base de datos SQLite generada por `api.py` con el historial de mediciones y marca de tiempo UTC.
* **`esp32_bascula.ino`**: Firmware del ESP32. Conecta a la red institucional (`Tec`) con `esp_eap_client.h` (`ssid`, `EAP_USERNAME`, `EAP_PASSWORD`), tara la celda al iniciar, promedia lecturas (`get_units(5)`), filtra valores menores a `0.02` en magnitud y envía `{"peso": ...}` cada 2 segundos vía `WiFiClientSecure` y `HTTPClient`.
* **`calibracion_hx711.ino`**: Sketch auxiliar para ajustar `factor_calibracion` en vivo desde el Monitor Serie (`+`, `++`, `-`, `--`, `t`).
* **`monitor_tiempo_real.m`**: Script en MATLAB que consulta `/lecturas`, `/promedio`, `/maximo` y `/minimo` con `webread()`, actualiza una gráfica con `animatedline` cada 2 segundos y muestra los tres indicadores en el título.

---

## Orden de Ejecución

### 1. Calibrar el Sensor (Opcional)

1. Sube `calibracion_hx711.ino` al ESP32 y abre el Monitor Serie a `115200` baudios sin peso encima.
2. Coloca un peso conocido y envía `+`, `++`, `-` o `--` hasta igualar la lectura real.
3. Copia el `Factor actual` a `factor_calibracion` en `esp32_bascula.ino`.

### 2. Levantar el Backend en GitHub Codespaces

1. Instala dependencias si hace falta:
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
3. Confirma `POST OK (201)` en el Monitor Serie y el guardado en la consola de `api.py`.

### 4. Graficar en Tiempo Real en MATLAB

1. Abre `monitor_tiempo_real.m` y asigna la URL base del Codespace (sin `/lecturas`) en `baseUrl`.
2. Ejecuta el script. Cierra la ventana de la gráfica para detener el bucle.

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