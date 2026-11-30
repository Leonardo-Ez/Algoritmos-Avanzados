# Laboratorio 5 (2025-2) — Algoritmo Genético binario: asignación de paquetes a camiones

> Enunciado: Laboratorio 5, curso Algoritmos Avanzados (1INF32), PUCP, 2025-2 (profesores Cueva, Tupia, Melgar). Transcrito del PDF original. Implementación: del alumno (sobre la plantilla del curso).

## Restricciones de la evaluación (para tenerlas presentes)

- Solo se permiten las librerías: `iostream`, `iomanip`, `climits`, `cmath`, `fstream`, `vector`, `map`, `pair`, `algorithm`, `cstring`.
- No se pueden usar plantillas o funciones no vistas en los cursos de programación de la especialidad.
- Cada función debe llevar un comentario con la forma de solución usada (si no, se pierde el derecho a reclamo en esa pregunta).
- Duración: 1h 50 min.

## Problema (20 puntos)

La empresa de transporte TUPIACU S.A.C. desea optimizar la asignación de paquetes a camiones, de tal forma que se **minimice el espacio sin usar** en los camiones. Siempre hay la cantidad necesaria de camiones para transportar los paquetes, y para el cálculo del desperdicio se deben considerar **todos** los camiones, así no tengan carga asignada.

### Ejemplo del enunciado

Para 6 paquetes:

| Paquete | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Peso en Kg | 150 | 100 | 180 | 50 | 120 | 10 |

Con 4 camiones:

| Camión | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| Capacidad de Camión | 250 | 200 | 200 | 100 |

**Respuesta de ejemplo:**

| Camiones | Paquetes |
|---|---|
| 1 | 3 |
| 2 | 4, 5, 6 |
| 3 | 1 |
| 4 | 2 |

## Qué implementar

Desarrollar un algoritmo genético con **genes binarios** (0 y 1) que obtenga la mejor solución, considerando:

- Población inicial de **10 individuos**.
- Tasa de selección de **30%**.
- Tasa de casamiento (punto de casamiento) de **50%**.
- Máximo de **5 iteraciones**.

## Instancia usada en `main.cpp`

La misma del ejemplo del enunciado: `pesos = {150, 100, 180, 50, 120, 10}`, `capacidades = {250, 200, 200, 100}`.

## Comprobación

Fitness = porcentaje de uso promedio de los 4 camiones (se maximiza, equivale a minimizar el desperdicio). El AG encontró un promedio de uso de **0.855** (85.5%). Verificado por fuerza bruta (las 4096 asignaciones posibles de 6 paquetes en 4 camiones): el **óptimo global es 0.8575** (85.75%), con la asignación paquete→camión `[2,4,3,2,1,3]` (capacidades usadas: 120/250, 200/200, 190/200, 100/100). El resultado del AG queda a solo 0.25 puntos porcentuales del óptimo.

## Preguntas para pensar antes de programar

1. ¿Cómo codificas en binario "a qué camión va cada paquete" si hay 4 camiones (2 bits por paquete) pero el número de camiones no siempre es potencia de 2?
2. ¿Cuál es la función de fitness? Ojo: el objetivo es **minimizar** desperdicio, pero la plantilla de ruleta asume que mayor fitness = mejor individuo — ¿cómo lo resuelves?
3. ¿Qué hace que un cromosoma sea una "aberración" en este problema (a diferencia de la mochila, donde era pasarse del peso)?
