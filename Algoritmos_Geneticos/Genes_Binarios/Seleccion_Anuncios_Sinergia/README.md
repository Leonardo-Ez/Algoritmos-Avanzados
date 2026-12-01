# Ejercicio - AG binario: selección de anuncios con sinergia y presupuesto

> Enunciado e instancia de prueba: redactados por Claude (Anthropic) como práctica de AG binario. Implementación: Hector Leonardo Bonifacio Espinoza :).

## Problema

Una agencia de publicidad tiene 6 anuncios posibles para una campaña. Cada anuncio tiene un costo y un alcance (personas que llegaría a impactar). El presupuesto máximo es 70. Además, algunos **pares** de anuncios se refuerzan mutuamente: si ambos del par se eligen a la vez, se suma un **bono de sinergia** al alcance total (a diferencia de la redundancia del ejercicio de diabetes, aquí el bono **suma**, no resta). Se quiere **maximizar el alcance total** (incluyendo bonos) sin pasarse del presupuesto.

| Anuncio | Costo | Alcance |
|---|---|---|
| A1 | 30 | 500 |
| A2 | 20 | 300 |
| A3 | 25 | 400 |
| A4 | 15 | 200 |
| A5 | 35 | 450 |
| A6 | 10 | 150 |

Pares con sinergia (bono si ambos están presentes). El bono es una cantidad **fija de alcance** (personas) que se suma directo, no un porcentaje del alcance de los anuncios del par:

| Par | Bono |
|---|---|
| A1 - A2 | +100 |
| A3 - A6 | +50 |
| A2 - A5 | +80 |

Presupuesto máximo: **70**.

**Regla exacta de aplicación de los bonos:** cada par de la tabla se evalúa **por separado**. Un par aporta su bono si y solo si sus dos anuncios están incluidos; si falta uno de los dos, ese par no aporta nada (no hay bono "parcial"). No hay límite de cuántos pares pueden estar activos a la vez, ni exclusividad entre pares: si se cumplen 2 o 3 pares simultáneamente (incluso si comparten un anuncio, como A2 que aparece en A1-A2 y en A2-A5), se suman **todos** los bonos que correspondan, uno por cada par cumplido. Por ejemplo, si el cromosoma incluye A1, A2 y A5, se cumplen a la vez los pares A1-A2 (+100) y A2-A5 (+80): el alcance incluye **ambos** bonos (+180 en total), no solo uno de los dos aunque A2 participe en los dos pares.

## Qué implementar

Algoritmo genético **binario** (un gen por anuncio: 1 = incluido, 0 = no incluido) que maximice el alcance total sin exceder el presupuesto.

- Cromosoma de 6 genes (uno por anuncio).
- Fitness = suma de alcances de los anuncios incluidos + todos los bonos de sinergia cuyos dos anuncios estén incluidos.
- Aberración: cuando la suma de costos de los anuncios incluidos supera el presupuesto (70). También es aberración el cromosoma vacío (ningún anuncio elegido).
- Población inicial: no menor a 15 individuos, generados al azar.
- Selección por ruleta, con tasa de selección de **50%** (ese % de la población pasa a ser candidatos a padres).
- Punto de casamiento al **50%** del cromosoma (corte en la mitad: hijo = primera mitad de un padre + segunda mitad del otro).
- Mutación: 10% de los individuos.
- No se pide operador de inversión.

## Antes de programar (a mano)

1. Calcula el fitness del cromosoma `100100` (A1 y A4 incluidos). ¿Es válido (respeta el presupuesto)?
2. Calcula el fitness de `011010` (A2, A3, A5). ¿Hay algún bono de sinergia activo ahí? ¿Es válido?
3. ¿Por qué la sinergia hace que el fitness **no** sea simplemente la suma de "alcance por gen" independiente uno del otro, como si fuera la mochila simple del ejercicio `mochila_0_1`? ¿En qué parte del cálculo del fitness tienes que mirar el cromosoma completo y no gen por gen?

## Comprobación

La mejor solución encontrada fue el cromosoma `0 1 1 1 0 1` (A2, A3, A4, A6), con **alcance 1100** (costo 70, justo en el presupuesto; alcance base 1050 + bono A3-A6 de +50). Verificado por fuerza bruta (las 64 combinaciones posibles de 6 anuncios): el **óptimo global también es 1100**, con ese mismo cromosoma — no hay ninguna combinación válida mejor.

## Preguntas

1. ¿El operador de cruce de un punto puede "romper" una sinergia que ya tenían ambos padres? Piensa en un ejemplo concreto con dos padres que sí tengan activa la sinergia A1-A2.
2. Con presupuesto 70 y los 6 anuncios costando 135 en total, ¿cuántos anuncios como máximo podrías incluir sin pasarte (en el mejor de los casos)?
