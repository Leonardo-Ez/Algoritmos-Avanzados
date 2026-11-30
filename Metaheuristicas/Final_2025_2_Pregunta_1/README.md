# Examen Final (2025-2) / Segundo Examen (2026-1) — Pregunta 1: GRASP construcción

> Enunciado: examen del curso Algoritmos Avanzados (1INF32), PUCP (profesores Cueva, Tupia, Corcuera/Melgar según la edición). El mismo problema, con los mismos datos, aparece tanto en el Final 2025-2 como en el Segundo Examen 2026-1. Implementación: del alumno.

## Restricciones de la evaluación (para tenerlas presentes)

- Solo se permiten las librerías: `iostream`, `iomanip`, `climits`, `cmath`, `fstream`, `vector`, `map`, `algorithm`, `string`, `cstring`.
- No se pueden usar plantillas o funciones no vistas en los cursos de programación de la especialidad. No se pueden usar variables globales.
- Cada función debe llevar un comentario con la forma de solución usada.
- **La solución debe estar implementada con GRASP; cualquier otro tipo de algoritmo invalida la respuesta.**

## Problema (10 puntos)

La distribuidora farmacéutica MediExpress S.A.C necesita repartir pedidos de medicamentos a farmacias ubicadas en distintas zonas de la ciudad usando su flota de camiones. Cada pedido tiene un peso específico y corresponde a una zona de entrega. Cada camión tiene una capacidad máxima de carga (en kg) y un costo de entrega que varía según la zona a la que se dirija. Se desea **minimizar el costo total de entrega** asignando todos los pedidos a los camiones, respetando:

1. Cada pedido debe ser asignado a exactamente un camión (no se puede dividir un pedido).
2. La suma de los pesos de los pedidos asignados a un camión no puede exceder su capacidad máxima.
3. Todos los pedidos deben ser entregados.
4. El costo de asignar un pedido al camión `j` es `costo_entrega[j][zona_del_pedido]` (costo fijo por cada entrega a esa zona).

### Datos del problema

Camiones:

| Camión | Capacidad (kg) |
|---|---|
| 1 | 40 |
| 2 | 35 |
| 3 | 50 |

Pedidos:

| Pedido | Peso (kg) | Zona |
|---|---|---|
| A | 15 | 1 |
| B | 10 | 2 |
| C | 20 | 1 |
| D | 12 | 2 |
| E | 8 | 1 |
| F | 18 | 2 |

Costo de entrega por zona (`costo_entrega`):

| Camión \ Zona | 1 | 2 |
|---|---|---|
| 1 | 4 | 9 |
| 2 | 7 | 3 |
| 3 | 5 | 6 |

## Qué implementar

Plantear un algoritmo **GRASP construcción** que resuelva el problema, con `α = 0.20` y al menos 1000 soluciones construidas, imprimiendo la mejor.

Ejemplo de output esperado:

```
Camión 1: C, A - 35/40 kg
Camión 2: F, D - 30/35 kg
Camión 3: B, E - 18/50 kg
Costo total: 25 soles
```
