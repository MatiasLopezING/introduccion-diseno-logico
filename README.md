# Introducción al Diseño Lógico (UNLP) — Trabajos prácticos

Repositorio con la implementación práctica (código y proyectos de Quartus) de trabajos de la materia **Introducción a los Sistemas Lógicos y Digitales / Introducción al Diseño Lógico** (FI-UNLP).

> Nota: este repo contiene **implementación y simulaciones**. No incluye informe (PDF) salvo los enunciados.

## Estructura

- `Entregable0/` — Programas en C (punto fijo)
- `Entregable2/` — Proyecto en Quartus (MEF semáforos)
- `Integrador/` — Proyecto integrador en Quartus

## Cómo usar

### Entregable 0 (C)

Archivos principales:
- `Grupo2f.c`: decimal → Q(7,8) en hex
- `Grupo2g.c`: Q(7,8) en hex → decimal
- `Grupo2h.c`: ingresa `m`, `b`, `x` y calcula `y = m*x + b` en punto fijo

Compilación rápida (MinGW / GCC):

```bash
gcc -std=c11 -Wall -Wextra -O2 Entregable0/Grupo2f.c -o Grupo2f
gcc -std=c11 -Wall -Wextra -O2 Entregable0/Grupo2g.c -o Grupo2g
gcc -std=c11 -Wall -Wextra -O2 Entregable0/Grupo2h.c -o Grupo2h
```

Restricción del enunciado: no usar `float`, `double` ni funciones de `math.h`.

### Entregable 2 (Quartus)

Abrir el proyecto en Quartus desde:
- `Entregable2/TE2_GRUPO02_Quartus/ProyectoEntregable2.qpf`

### Integrador (Quartus)

Abrir el proyecto en Quartus desde:
- `Integrador/QUARTUS_GRUPO02/Quartus/Integrador.qpf`

## Enunciados / informe

Por decisión, **no se incluyen PDFs** (enunciados o informes) para no publicar material de cátedra/soluciones. El foco del repo es mostrar la implementación (C y Quartus).
