# Ejercicio - AG numérico (enteros): mezcla óptima de producción

> Enunciado e instancia de prueba: redactados por Claude (Anthropic) como práctica de AG con genes numéricos. Implementación: Hector Leonardo Bonifacio Espinoza :).

## Problema

Una fábrica produce 3 productos. Cada producto usa una cantidad de horas-máquina y de materia prima (kg) por unidad, y deja una ganancia por unidad. Hay un límite de horas-máquina y de materia prima disponibles. Se quiere decidir **cuántas unidades producir de cada producto** para **maximizar la ganancia total**, sin exceder ninguno de los dos recursos.

| Producto | Ganancia/unidad | Horas-máquina/unidad | Materia prima (kg)/unidad |
|---|---|---|---|
| P1 | 5 | 1 | 4 |
| P2 | 4 | 2 | 1 |
| P3 | 6 | 3 | 2 |

Recursos disponibles: **30 horas-máquina**, **40 kg de materia prima**.

## Qué implementar

A diferencia de los ejercicios numéricos anteriores (donde cada gen era "a qué servidor/línea va cada tarea", un índice de 0 a N-1), aquí **cada gen es directamente una cantidad a producir**: el cromosoma es `[x1, x2, x3]`, donde `xi` es el número de unidades del producto `i` (un entero, por ejemplo entre 0 y 15).

- Fitness = `5*x1 + 4*x2 + 6*x3` (la ganancia total; se maximiza directamente, sin necesidad de invertir nada).
- Aberración: cuando `1*x1 + 2*x2 + 3*x3 > 30` (horas-máquina) o `4*x1 + 1*x2 + 2*x3 > 40` (materia prima).
- Población inicial: no menor a 15 individuos, genes generados al azar dentro de un rango razonable (ej. 0 a 15 cada uno), descartando los que sean aberración.
- Selección por ruleta, con tasa de selección de **50%** (ese % de la población pasa a ser candidatos a padres).
- Punto de casamiento al **50%** del cromosoma (igual que con cromosomas binarios, pero cortando el vector de 3 enteros, no de bits): con 3 genes, 50% redondeado = corte después del gen 2 (hijo = primeros 2 genes de un padre + el gen 3 del otro).
- Mutación: 20% de los individuos — aquí la mutación NO es "voltear un bit": es sumar o restar una pequeña cantidad entera a un gen (ej. ±1 a ±3), respetando el rango válido y sin volverse aberración.

## Antes de programar (a mano)

1. Evalúa el fitness y valida factibilidad de `[5, 5, 2]`.
2. Evalúa el fitness y valida factibilidad de `[0, 10, 5]`.
3. Si tuvieras dos padres `[5, 5, 2]` y `[0, 10, 5]` y cruzas con el punto de casamiento al 50% (corte después del gen 2: hijo1 = genes 1-2 del padre1 + gen 3 del padre2), ¿qué cromosoma sale? ¿Es válido?

## Comprobación

La mejor solución encontrada fue el cromosoma `7 10 1` (7 unidades de P1, 10 de P2, 1 de P3), con **ganancia 81** (horas-máquina: 7+20+3=30, justo en el límite; materia prima: 28+10+2=40, justo en el límite). Verificado por fuerza bruta (todas las combinaciones factibles de `x1,x2,x3`): el **óptimo global también es 81**, con ese mismo cromosoma — no hay ninguna combinación válida mejor. El GA no siempre llega a 81 en todas las corridas (a veces se queda en soluciones cercanas como 78), lo cual es esperable en un algoritmo genético con población e iteraciones limitadas.

## Preguntas

1. ¿Por qué la mutación de "sumar/restar una cantidad" tiene más sentido aquí que un "bit flip"? ¿Qué pasaría si mutaras cambiando un gen a un valor completamente aleatorio nuevo en vez de sumar/restar una pequeña cantidad?
2. ¿Qué rango máximo le pondrías a cada gen para que no sea ni demasiado chico (que corte soluciones válidas) ni demasiado grande (que la mayoría de individuos iniciales salgan aberración)? Justifica con los datos del problema.
