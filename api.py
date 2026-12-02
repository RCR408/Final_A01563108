from datetime import datetime, timezone
import os
import sqlite3
from flask import Flask, jsonify, request
from flask_cors import CORS

app = Flask(__name__)
CORS(app)

DB_PATH = os.path.join(os.path.dirname(__file__), "bascula.db")


def get_db_connection():
  conn = sqlite3.connect(DB_PATH)
  conn.row_factory = sqlite3.Row
  return conn


def init_db():
  conn = sqlite3.connect(DB_PATH)
  conn.execute("""
        CREATE TABLE IF NOT EXISTS lecturas (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            peso REAL NOT NULL,
            timestamp TEXT NOT NULL
        )
    """)
  conn.commit()
  conn.close()


# --- CREATE (POST) ---
@app.route("/lecturas", methods=["POST"])
def crear_lectura():
  data = request.get_json()
  peso = data.get("peso")

  if peso is None:
    return jsonify({"mensaje": "Falta el dato 'peso'"}), 400

  peso = round(float(peso), 2)
  timestamp = data.get("timestamp", datetime.now(timezone.utc).isoformat())

  conn = get_db_connection()
  cursor = conn.execute(
      "INSERT INTO lecturas (peso, timestamp) VALUES (?, ?)",
      (peso, timestamp),
  )
  conn.commit()
  nueva_id = cursor.lastrowid
  conn.close()

  return (
      jsonify({
          "mensaje": "Lectura registrada con éxito",
          "id": nueva_id,
          "peso": peso,
      }),
      201,
  )


# --- READ ALL (GET) ---
@app.route("/lecturas", methods=["GET"])
def obtener_lecturas():
  conn = get_db_connection()
  filas = conn.execute(
      "SELECT * FROM lecturas ORDER BY id DESC LIMIT 100"
  ).fetchall()
  conn.close()
  return jsonify([dict(fila) for fila in filas]), 200


# --- READ ONE (GET) ---
@app.route("/lecturas/<int:id>", methods=["GET"])
def obtener_lectura(id):
  conn = get_db_connection()
  fila = conn.execute("SELECT * FROM lecturas WHERE id = ?", (id,)).fetchone()
  conn.close()

  if fila is None:
    return jsonify({"mensaje": "Lectura no encontrada"}), 404
  return jsonify(dict(fila)), 200


# --- UPDATE (PUT) ---
@app.route("/lecturas/<int:id>", methods=["PUT"])
def actualizar_lectura(id):
  data = request.get_json()
  conn = get_db_connection()
  fila = conn.execute("SELECT * FROM lecturas WHERE id = ?", (id,)).fetchone()

  if fila is None:
    conn.close()
    return jsonify({"mensaje": "Lectura no encontrada"}), 404

  nuevo_peso = (
      round(float(data["peso"]), 2) if "peso" in data else fila["peso"]
  )

  conn.execute(
      "UPDATE lecturas SET peso = ? WHERE id = ?",
      (nuevo_peso, id),
  )
  conn.commit()
  conn.close()

  return jsonify({"mensaje": "Lectura actualizada con éxito"}), 200


# --- DELETE (DELETE) ---
@app.route("/lecturas/<int:id>", methods=["DELETE"])
def eliminar_lectura(id):
  conn = get_db_connection()
  cursor = conn.execute("DELETE FROM lecturas WHERE id = ?", (id,))
  conn.commit()
  conn.close()

  if cursor.rowcount == 0:
    return jsonify({"mensaje": "Lectura no encontrada"}), 404
  return jsonify({"mensaje": "Lectura eliminada con éxito"}), 200


# --- INDICADORES INDIVIDUALES (Punto 2.6) ---
@app.route("/promedio", methods=["GET"])
def obtener_promedio():
  conn = get_db_connection()
  fila = conn.execute("SELECT AVG(peso) as promedio FROM lecturas").fetchone()
  conn.close()
  return jsonify({"promedio_peso": round(fila["promedio"] or 0.0, 2)}), 200


@app.route("/maximo", methods=["GET"])
def obtener_maximo():
  conn = get_db_connection()
  fila = conn.execute("SELECT MAX(peso) as maximo FROM lecturas").fetchone()
  conn.close()
  return jsonify({"peso_maximo": round(fila["maximo"] or 0.0, 2)}), 200


@app.route("/minimo", methods=["GET"])
def obtener_minimo():
  conn = get_db_connection()
  fila = conn.execute(
      "SELECT MIN(peso) as minimo FROM lecturas WHERE peso > 0"
  ).fetchone()
  conn.close()
  return jsonify({"peso_minimo": round(fila["minimo"] or 0.0, 2)}), 200


if __name__ == "__main__":
  init_db()
  app.run(debug=True, host="0.0.0.0", port=5003)