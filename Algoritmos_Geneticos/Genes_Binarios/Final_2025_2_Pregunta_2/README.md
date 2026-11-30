# Examen Final (2025-2) / Segundo Examen (2026-1) — Pregunta 2: AG binario (selección de características)

> Enunciado: examen del curso Algoritmos Avanzados (1INF32), PUCP (profesores Cueva, Tupia, Corcuera/Melgar según la edición). El mismo problema, con los mismos datos, aparece tanto en el Final 2025-2 como en el Segundo Examen 2026-1. Implementación: del alumno.

## Restricciones de la evaluación (para tenerlas presentes)

- Solo se permiten las librerías: `iostream`, `iomanip`, `climits`, `cmath`, `fstream`, `vector`, `map`, `algorithm`, `string`, `cstring`.
- No se pueden usar plantillas o funciones no vistas en los cursos de programación de la especialidad. No se pueden usar variables globales.
- **No desarrollar el operador de inversión** (punto i del enunciado).

## Problema (10 puntos)

Para el diagnóstico de enfermedades como la diabetes, se dispone de un conjunto de **variables predictoras** (características) que permiten predecir el riesgo de diabetes. Cada característica tiene un **peso predictivo individual `pᵢ ∈ [0,1]`**: a mayor peso, más útil es la variable predictora. Sin embargo, cuando se combinan algunas características consideradas redundantes, no aportan tanto para la predicción.

### Datos del problema

Características (n = 8):

| Caract. | Peso predictivo (pᵢ) | Descripción |
|---|---|---|
| F1 | 0.85 | Edad del paciente |
| F2 | 0.72 | Índice de masa corporal |
| F3 | 0.91 | Nivel de glucosa |
| F4 | 0.60 | Presión sistólica |
| F5 | 0.78 | Colesterol total |
| F6 | 0.45 | Horas de ejercicio |
| F7 | 0.88 | Antecedentes familiares |
| F8 | 0.55 | Horas de sueño |

Pares redundantes (si ambas características de un par están presentes a la vez, su contribución conjunta se reduce por el factor `dᵢⱼ`):

| Caract. i | Caract. j | Reducción (dᵢⱼ) |
|---|---|---|
| F1 | F3 | 0.30 |
| F1 | F7 | 0.25 |
| F3 | F7 | 0.20 |
| F2 | F5 | 0.35 |
| F4 | F8 | 0.15 |

Ejemplo: si F1 y F3 están presentes a la vez, su contribución conjunta es `0.7*(0.85+0.91) = 1.232` (en vez de `0.85+0.91=1.76`). Si están F1, F3 y F7: `0.7*(F1+F3) + 0.75*F7`, porque cada característica solo se reduce **una vez** (con el primer par redundante que la involucre): F1 ya se redujo con el par F1-F3, así que al par F1-F7 solo se le reduce la contribución de F7.

### Ejemplo de población y fitness esperado

| Individuo | Características | Peso neto | Cantidad |
|---|---|---|---|
| I1 (mejor) | F3, F5 | 1.69 | 2 |
| I2 | F1, F5 | 1.63 | 2 |
| I3 | F3, F7 | 1.59 | 2 |
| I4 | F1, F3, F7 | 1.89 | 3 |

I1 {F3, F5} gana porque ambas tienen peso alto y no comparten redundancia, usando solo 2 características. I4 {F1, F3, F7} tiene peso bruto más alto, pero la triple redundancia (0.30+0.25+0.20 = 0.75) lo penaliza al dividir entre 3 características.

> Nota: con la fórmula del enunciado, I3 (F3, F7, con reducción 0.20 por el par F3-F7) da `0.80*(0.91+0.88) = 1.432`, no 1.59 — parece un error de tipeo del propio examen (verificado a mano: I1=1.69, I2=1.63 e I4=1.892 sí coinciden exacto).

## Qué implementar

Algoritmo genético **binario** (un gen por característica: 1 = incluida, 0 = no incluida) que encuentre el conjunto de características **más corto** que mejor diagnostique diabetes (combinando peso neto y cantidad de características).

a) Solución: el menor número de características que diagnostiquen con mayor certeza.
b) Población inicial generada aleatoriamente.
c) Tamaño de población inicial: **no menor a 15**.
d) Fitness aplicado al individuo (a mayor fitness, mejor individuo).
e) Selección por **ruleta**.
f) Función que elimine aberraciones.
g) Casamiento (crossover): tasa de casamiento = **50%** de la población, siempre generan 2 hijos.
h) Mutación: tasa de **10%** de individuos de la población.
i) **No** desarrollar el operador de inversión.
