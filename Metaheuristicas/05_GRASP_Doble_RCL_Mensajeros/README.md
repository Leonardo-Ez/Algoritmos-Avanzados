# Ejercicio 05 - GRASP: fase de construcción con DOBLE RCL (mensajería con prioridades)

> Enunciado e instancia de prueba: redactados por Claude (Anthropic) como práctica de GRASP con doble RCL (dos decisiones independientes, cada una con su propia RCL). Implementación: Hector Leonardo Bonifacio Espinoza :).

## Problema

La empresa de delivery RapidGo tiene 5 pedidos pendientes y 3 mensajeros disponibles. Cada pedido tiene una distancia (km) y una prioridad (menor número = más urgente). Cada mensajero tiene una velocidad distinta (km/h). Un mensajero puede atender varios pedidos, uno después de otro (su tiempo se va acumulando). Se quiere **minimizar el makespan**: el tiempo del mensajero que termina más tarde.

| Pedido | Distancia (km) | Prioridad |
|---|---|---|
| P1 | 12 | 1 |
| P2 | 8 | 1 |
| P3 | 15 | 2 |
| P4 | 6 | 2 |
| P5 | 10 | 3 |

| Mensajero | Velocidad (km/h) |
|---|---|
| M1 | 20 |
| M2 | 15 |
| M3 | 25 |

Reglas:
- Todos los pedidos de una prioridad deben quedar asignados antes de pasar a la siguiente (no hace falta que se hayan *completado*, solo asignado).
- Tiempo de un pedido en un mensajero = `distancia / velocidad` del mensajero (horas).
- El tiempo de un mensajero se acumula: si ya tiene pedidos asignados, el siguiente pedido empieza cuando termina el anterior.

## Qué implementar: construcción con DOBLE RCL

A diferencia de los ejercicios anteriores (donde la RCL era sobre pares ya combinados, o la asignación a un camión/línea era determinista), aquí cada paso de la construcción toma **dos decisiones independientes**, cada una con su propia RCL:

**Paso A — RCL1 sobre pedidos:** de los pedidos pendientes que pertenecen a la prioridad más urgente todavía sin asignar del todo, el mérito es la distancia (se MAXIMIZA: se favorecen los pedidos más largos, para no dejarlos para el final).
- `beta1` = mayor distancia entre esos pedidos, `tau1` = menor.
- `umbral1 = beta1 - alfa*(beta1 - tau1)`
- `RCL1 = { pedidos : distancia >= umbral1 }`
- Elige un pedido al azar de RCL1.

**Paso B — RCL2 sobre mensajeros:** ya con el pedido del paso A fijo, el mérito de cada mensajero es el tiempo en que **terminaría ese pedido** si se lo asignas (su tiempo acumulado actual + `distancia/velocidad`). Se MINIMIZA.
- `beta2` = menor tiempo resultante entre los 3 mensajeros, `tau2` = mayor.
- `umbral2 = beta2 + alfa*(tau2 - beta2)`
- `RCL2 = { mensajeros : tiempo_resultante <= umbral2 }`
- Elige un mensajero al azar de RCL2, asígnale el pedido y actualiza su tiempo acumulado.

Repite A y B hasta que los 5 pedidos estén asignados. Repite toda la construcción `ITERACIONES` veces (alfa = 0.3) y guarda la mejor (menor makespan).

## Antes de programar (a mano, con alfa = 0.3)

1. Prioridad 1 tiene a P1 (12 km) y P2 (8 km). Calcula `beta1`, `tau1`, `umbral1` y la RCL1 del primer paso.
2. Supón que sale P1. Los 3 mensajeros parten en tiempo 0. Calcula el tiempo resultante de P1 en cada uno, y con eso `beta2`, `tau2`, `umbral2` y la RCL2.
3. Supón que P1 queda en M3. Sigue con el segundo pedido de prioridad 1 (P2): recalcula RCL1 (ya solo queda P2 en esa prioridad, ¿qué pasa con una RCL de un solo candidato?) y luego RCL2 (ojo: M3 ya no parte de 0).

## Comprobación

La mejor solución encontrada fue M1: P3 (0.75h) — M2: P2, P4 (0.93h) — M3: P1, P5 (0.88h), con **makespan 0.93h**. Verificado por fuerza bruta (las 243 asignaciones posibles de 5 pedidos en 3 mensajeros; la restricción de prioridad solo condiciona el orden de construcción, no qué agrupación final es válida): el **óptimo global es 0.90h**, con los pedidos de 6 y 10 km juntos en el mensajero de velocidad 20. El resultado del GRASP queda a solo 0.03h (≈3.6%) del óptimo — esperable, ya que esta construcción no incluye fase de mejora.

## Preguntas

1. ¿Por qué hace falta una RCL2 "adaptativa" (recalculada en cada paso) y no se puede calcular el mejor mensajero para cada pedido una sola vez al principio?
2. Si en vez de doble RCL usaras una RCL única sobre pares (pedido, mensajero) como en el ejercicio 04, ¿el mérito sería el mismo? ¿Por qué ahí sí tenía sentido usar pares y aquí se pidió separarlo en dos pasos?
3. ¿Qué pasa con el makespan si cambias el criterio de la RCL1 de "mayor distancia" a "menor distancia" (atender primero lo rápido)? ¿Puedes anticipar si empeora o mejora antes de programarlo?
