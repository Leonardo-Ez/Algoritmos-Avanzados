# Ejercicio 04 - GRASP: fase de construcción (reparto a camiones con costo por zona)

> Enunciado e instancia de prueba: redactados por Claude (Anthropic) como práctica para el examen final (estilo Cueva). Implementación: Hector Leonardo Bonifacio Espinoza :).

## Problema

Un almacén regional de salud debe repartir 6 pedidos de insumos médicos entre 3 camiones disponibles. Cada pedido tiene un peso (kg) y pertenece a una zona (1 o 2). Cada camión tiene una capacidad máxima, y transportar un pedido cuesta distinto según la zona del pedido y el camión que lo lleve (tabla de costos). TODOS los pedidos deben ser repartidos (no se puede dejar ninguno sin asignar). Se quiere **MINIMIZAR** el costo total.

| Camión | Capacidad | Costo zona 1 | Costo zona 2 |
|---|---|---|---|
| 1 | 25 | 3 | 8 |
| 2 | 30 | 6 | 4 |
| 3 | 20 | 5 | 5 |

| Pedido | Peso | Zona |
|---|---|---|
| A | 10 | 1 |
| B | 8 | 2 |
| C | 12 | 1 |
| D | 6 | 2 |
| E | 9 | 1 |
| F | 7 | 2 |

## Qué implementar

Fase de construcción de GRASP:

- **Candidatos:** todos los pares (pedido, camión) tales que el pedido no ha sido asignado todavía y cabe en la capacidad que le queda a ese camión.
- **Mérito** `c(pedido, camión)` = costo de llevar ese pedido en ese camión (según su zona) → se **MINIMIZA**: el mejor par es el de menor costo.
- En cada paso (**adaptativo**, porque la capacidad restante cambia):
  - `beta` = menor costo entre los pares candidatos
  - `tau` = mayor costo entre los pares candidatos
  - `umbral = beta + alfa * (tau - beta)`
  - `RCL = { pares : costo <= umbral }`
  - se elige **un** par al azar de la RCL, se asigna ese pedido a ese camión y se resta su peso de la capacidad restante del camión.
- La construcción termina cuando los 6 pedidos están asignados.

Repite la construcción `ITERACIONES` veces (alfa = 0.4) y guarda la mejor asignación (menor costo total) encontrada.

## Comprobación

Con `costo = peso × costoZona`, la mejor asignación encontrada fue Camión 1: C, A — Camión 2: B, F, D — Camión 3: E, con **costo total 195**. Verificado por fuerza bruta (729 asignaciones posibles): **195 es el óptimo global** de esta instancia.

## Antes de programar (a mano, con alfa = 0.4)

1. Lista los pares (pedido, camión) válidos en el primer paso (todos los pedidos y camiones están libres todavía) y el costo de cada uno.
2. Paso 1: ¿cuánto valen `beta`, `tau` y el `umbral`? ¿Qué pares forman la RCL?
3. Supón que sale el par (E, camión 1). Paso 2: ¿cuánta capacidad le queda al camión 1? Recalcula los pares candidatos (ya sin E, y sin los que no quepan en el camión 1 restante), `beta`, `tau`, `umbral` y RCL.

## Preguntas (resuélvelas tú, no hace falta responderlas en el código)

1. ¿Qué asignación da el voraz puro (alfa = 0)? ¿Cuál es su costo total?
2. ¿Por qué este problema es "adaptativo" y no se puede calcular `c(x)` una sola vez al principio, como en la mochila del ejercicio 01?
3. ¿Puede quedar un pedido sin ningún camión candidato a mitad de la construcción (que ningún camión tenga capacidad libre para él)? ¿Qué tendría que pasar para que eso ocurra con esta instancia?
