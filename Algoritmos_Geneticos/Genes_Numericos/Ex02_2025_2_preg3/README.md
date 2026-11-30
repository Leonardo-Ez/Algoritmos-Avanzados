# Examen Final (2025-2) / Segundo Examen (2026-1) — Pregunta 3: AG con genes enteros (balanceo de servidores)

> Enunciado: examen del curso Algoritmos Avanzados (1INF32), PUCP (profesores Cueva, Tupia, Corcuera/Melgar según la edición). El mismo problema, con los mismos datos, aparece tanto en el Final 2025-2 como en el Segundo Examen 2026-1. Implementación: del alumno.

## Restricciones de la evaluación (para tenerlas presentes)

- Solo se permiten las librerías: `iostream`, `iomanip`, `climits`, `cmath`, `fstream`, `vector`, `map`, `algorithm`, `string`, `cstring`.
- No se pueden usar plantillas o funciones no vistas en los cursos de programación de la especialidad. No se pueden usar variables globales.
- **Genes representados por números enteros. Si se observa desarrollo basado en cromosomas binarios, la respuesta no será calificada.**

## Problema (10 puntos)

La empresa Tupia Cloud Host ofrece servicios de alojamiento web para cientos de clientes, usando varios servidores físicos. Cada servicio tiene un tiempo estimado de procesamiento y puede ejecutarse en cualquier servidor (características similares), pero **cada servicio debe asignarse a un único servidor**.

Si demasiados servicios se concentran en un mismo servidor, este se vuelve un cuello de botella mientras otros quedan subutilizados. Se desea distribuir **todos los servicios** de manera que la carga de trabajo quede lo más equilibrada posible: se calcula la carga total de cada servidor (suma de tiempos de los servicios asignados), se identifica la **carga máxima** (la del servidor más ocupado), y el objetivo es **minimizar esa carga máxima**.

### Datos de entrada

- Un arreglo con el tiempo de procesamiento de cada tarea/servicio.
- El número de servidores disponibles.

### Salida

- El servidor al que fue asignada cada tarea.
- La carga total de cada servidor.
- La carga máxima alcanzada por un servidor.

### Ejemplo

| Tarea | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| Tiempo | 15 | 10 | 8 | 20 | 5 | 12 | 18 | 7 |

Número de servidores: **4**

Asignación propuesta: `[1,1,3,4,3,3,2,2]`

Cargas obtenidas: Servidor 1: 25 — Servidor 2: 25 — Servidor 3: 25 — Servidor 4: 20

La carga máxima es **25**; el algoritmo debe buscar una asignación que reduzca ese valor.

## Qué implementar

Algoritmo genético con **genes representados por números enteros** (el gen `i` indica a qué servidor va la tarea `i`):

- Población inicial de **10** soluciones.
- Tasa de selección: **50%**.
- Porcentaje de casamiento: **40%**.
- Tasa de mutación: **30%**.
- Probar primero con **10 iteraciones** y luego con **50 iteraciones**, indicando la diferencia entre ambas ejecuciones.

## Comprobación

Hallazgo documentado al comparar 10 vs. 50 iteraciones: con `NUMIND = 10`, la población a veces no logra bajar de la carga máxima de ejemplo (25) ni con 50 iteraciones. En una corrida que quedó atascada en 27, el mejor fitness mejoró rápido al inicio (33 → 30 → 28 → 27 en las primeras ~16 generaciones) y luego se congeló exactamente en 27 por las ~34 generaciones restantes. Es **convergencia prematura**: con una población tan chica (10 individuos) y bastante presión elitista (siempre se queda con los 10 mejores), se pierde diversidad rápido y el cruce/mutación dejan de producir algo mejor que el "campeón" actual — no es un bug de lógica, es justo la limitación que el enunciado pide observar al comparar 10 vs. 50 iteraciones (con 50 converge más seguido, pero no siempre garantizado).
