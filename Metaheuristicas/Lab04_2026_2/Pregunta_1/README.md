# Laboratorio 4 (2026-2) — Pregunta 1: GRASP construcción (ruteo de vehículos con capacidad)

> Enunciado: 4ta práctica (tipo B) del curso Algoritmos Avanzados (1INF32), PUCP (profesores Tupia, Cueva, Corcuera), Segundo Semestre 2026. PDF completo en [`../Lab04-202602.pdf`](../Lab04-202602.pdf). Implementación: del alumno.

## Restricciones de la evaluación (para tenerlas presentes)

- Solo se permiten las librerías: `iostream`, `iomanip`, `climits`, `cmath`, `fstream`, `vector`, `map`, `iterator`, `algorithm`, `cstring`.
- No se pueden usar plantillas o funciones no vistas en los cursos de programación de la especialidad. No se pueden usar variables globales.
- Cada función debe llevar un comentario con la forma de solución usada.

## Problema (10 puntos)

La empresa distribuidora de electrodomésticos ABC opera un almacén central desde el cual despacha pedidos diarios a sus clientes usando una flota de vehículos idénticos, cada uno con una capacidad de carga fija. Cada cliente tiene una demanda conocida (unidades a entregar) y una ubicación conocida, de modo que se dispone de las distancias entre el almacén y cada cliente, y entre cada par de clientes.

Reglas del reparto:

1. Cada cliente debe ser atendido exactamente una vez.
2. Toda ruta empieza y termina en el almacén.
3. La cantidad de electrodomésticos destinados a los clientes asignados a un mismo vehículo no puede superar su capacidad.
4. El mejor cliente (criterio de mérito) es aquel cuya distancia es la menor.

El objetivo es diseñar **el conjunto de rutas que minimice la distancia total recorrida por la flota**, empleando un algoritmo GRASP. La idea es plantear un grafo donde el primer nodo sea el almacén (nodo 0) y conectarlo con todos los clientes que pueden ser atendidos por un mismo camión.

Datos de entrada que debe manejar el programa:

- Cantidad de clientes.
- Cantidad de electrodomésticos a repartir por cliente (demanda).
- Ubicación de los clientes en un grafo que represente la ciudad (matriz de distancias).
- Cantidad de camiones de ABC, con sus respectivas capacidades (cantidad máxima de electrodomésticos que pueden llevar).

El algoritmo debe devolver **las rutas generadas y la distancia total recorrida**.

### Instancia de ejemplo (6 clientes, 3 camiones de capacidad 100)

Demandas:

| Cliente | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Demanda (unidades) | 30 | 40 | 25 | 50 | 20 | 35 |

Matriz de distancias (km) — nodo 0 es el almacén:

| | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| **0** | 0 | 12 | 15 | 9 | 14 | 10 | 18 |
| **1** | 12 | 0 | 10 | 17 | 20 | 20 | 14 |
| **2** | 15 | 10 | 0 | 11 | 19 | 22 | 22 |
| **3** | 9 | 17 | 11 | 0 | 8 | 21 | 16 |
| **4** | 14 | 20 | 19 | 8 | 0 | 13 | 12 |
| **5** | 10 | 20 | 22 | 21 | 13 | 0 | 16 |
| **6** | 18 | 14 | 22 | 16 | 12 | 16 | 0 |

## Qué implementar

Algoritmo **GRASP construcción** para el ruteo. El enunciado ya da el criterio de mérito ("el mejor cliente es aquel cuya distancia es la menor"), así que el mérito de cada candidato (cliente que todavía cabe en el vehículo actual) es su distancia al último nodo visitado de la ruta en construcción — se **minimiza**.

### Ejemplo de salida esperada, con α = 0.3

| Vehículo | Secuencia de nodos (ruta) | Demanda acumulada | Distancia del tramo (km) |
|---|---|---|---|
| 1 | 0 → 3 → 4 → 5 → 0 | 95 | 9 + 8 + 13 + 10 = 40 |
| 2 | 0 → 1 → 2 → 0 | 70 | 12 + 10 + 15 = 37 |
| 3 | 0 → 6 → 0 | 35 | 18 + 18 = 36 |

**Distancia total recorrida por la flota: 113 km**

### Ejemplo de salida esperada, con α = 0.5

| Vehículo | Secuencia de nodos (ruta) | Demanda acumulada | Distancia del tramo (km) |
|---|---|---|---|
| 1 | 0 → 3 → 2 → 1 → 0 | 95 | 42 |
| 2 | 0 → 4 → 6 → 0 | 85 | 44 |
| 3 | 0 → 6 → 0 | 20 | 20 |

**Distancia total recorrida por la flota: 106 km**

> Nota: así aparece textual en el PDF original, pero hay una inconsistencia de transcripción del propio enunciado en la tabla de α = 0.5 — el vehículo 3 repite el cliente 6 (que ya está en el vehículo 2) y no aparece el cliente 5 en ningún lado. Verificando con la matriz de distancias y la demanda acumulada indicada (20), la fila del vehículo 3 cuadra exactamente si se lee "cliente 5" en vez de "cliente 6": demanda del cliente 5 = 20 (coincide), y distancia 0→5→0 = 10+10 = 20 km (coincide con el total de 106 km). Tenlo en cuenta al verificar tu solución a mano.
