# Ejercicio - AG binario: cobertura de estaciones (el mismo tipo de problema del GRASP, ahora con AG)

> Enunciado e instancia de prueba: redactados por Claude (Anthropic) como práctica de AG binario sobre un problema de cobertura de conjuntos (set cover) — el mismo tipo de problema que resolviste con GRASP en `03_GRASP_Estaciones_Bomberos`, pero ahora con un algoritmo genético. Instancia distinta (no es la misma del ejercicio de GRASP). Implementación: pendiente (del alumno).

## Problema

Una municipalidad evalúa construir estaciones de bomberos para cubrir 6 distritos, al mínimo costo. Hay 5 estaciones candidatas, cada una con un costo y la lista de distritos que cubriría. Todos los distritos deben quedar cubiertos por al menos una estación construida.

| Estación | Costo | Distritos que cubre |
|---|---|---|
| E1 | 8 | {1, 2, 3} |
| E2 | 6 | {3, 4} |
| E3 | 9 | {1, 5, 6} |
| E4 | 5 | {2, 4} |
| E5 | 7 | {5, 6} |

## Qué implementar

Algoritmo genético **binario** (un gen por estación: 1 = se construye, 0 = no se construye) que minimice el costo total cubriendo los 6 distritos.

- Cromosoma de 5 genes.
- Fitness: como el objetivo es MINIMIZAR costo pero la ruleta necesita que "mayor fitness = mejor individuo", tienes que transformar el costo en algo que premie el costo bajo (por ejemplo `fitness = costoMaximoPosible - costoDelIndividuo`, o `fitness = 1/costo`). Define cuál usarás y por qué.
- Aberración: cuando el cromosoma **no cubre** los 6 distritos (sin importar el costo). El cromosoma vacío (`00000`) también es aberración.
- Población inicial: no menor a 15, generada al azar, descartando aberraciones.
- Selección por ruleta, con tasa de selección de **50%** (ese % de la población pasa a ser candidatos a padres).
- Punto de casamiento al **50%** del cromosoma (corte en la mitad: hijo = primera mitad de un padre + segunda mitad del otro).
- Mutación: 10% de los individuos.
- No se pide operador de inversión.

## Antes de programar (a mano)

1. ¿El cromosoma `01010` (E2 y E4) cubre los 6 distritos? Si no, ¿qué distrito(s) falta(n)?
2. Calcula el costo de `01110` (E2, E3, E4) y verifica si cubre todo.
3. Compara con `10101` (E1, E3, E5): ¿cubre todo? ¿cuál es más barato entre las dos opciones válidas que encontraste?

## Preguntas

1. En GRASP (ejercicio `03_GRASP_Estaciones_Bomberos`) construías la solución estación por estación, recalculando qué distritos faltaban. Acá en AG no hay ese paso a paso — ¿en qué momento del algoritmo genético se "entera" de si una combinación cubre o no los 6 distritos?
2. ¿Por qué cromosomas aberrantes (que no cubren todo) deben descartarse en vez de, por ejemplo, penalizarse con un fitness bajo pero dejarlos vivir en la población? (Pista: piensa qué pasaría si el cruce combina dos "casi cobertura" y el resultado tampoco cubre todo — ¿cuánto tardaría el algoritmo en encontrar una solución válida si las dejas competir con fitness bajo en vez de descartarlas?)
