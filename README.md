# Introducción al Diseño Lógico (FI-UNLP) — Implementaciones

Repositorio con implementaciones prácticas (código en C y proyectos en Quartus) realizadas para la materia **Introducción a los Sistemas Lógicos y Digitales / Introducción al Diseño Lógico** (FI-UNLP).

El objetivo de este repo es mostrar criterios de implementación: representación en **punto fijo**, diseño de **máquinas de estados**, y construcción/verificación de circuitos en **Quartus**.

## Contenido

- `Entregable0/` — Programas en C (punto fijo)  
	Ver guía: `Entregable0/README.md`
- `Entregable2/` — Proyecto en Quartus (MEF de semáforos)  
	Ver guía: `Entregable2/README.md`
- `Integrador/` — Proyecto integrador en Quartus (contador Up/Down 12-bit)  
	Ver guía: `Integrador/README.md`

## Tecnologías

- C (C11)
- Intel Quartus (BDF/BSF + VHDL/Verilog auxiliares + waveforms `.vwf`)

## Quick start

### Entregable 0 (C)

Compilar (MinGW/GCC):

```bash
gcc -std=c11 -Wall -Wextra -O2 Entregable0/Grupo2f.c -o Grupo2f
gcc -std=c11 -Wall -Wextra -O2 Entregable0/Grupo2g.c -o Grupo2g
gcc -std=c11 -Wall -Wextra -O2 Entregable0/Grupo2h.c -o Grupo2h
```

Notas:
- Se evita el uso de `float`, `double` y funciones de `math.h`.
- La salida decimal se obtiene a partir del valor en punto fijo (escala por potencias de 10).

### Entregable 2 (Quartus)

Abrir en Quartus:
- `Entregable2/TE2_GRUPO02_Quartus/ProyectoEntregable2.qpf`

### Integrador (Quartus)

Abrir en Quartus:
- `Integrador/QUARTUS_GRUPO02/Quartus/Integrador.qpf`

## Nota sobre enunciados/informes

Por decisión, este repo **no incluye PDFs** (enunciados o informes) para no publicar material de cátedra ni resoluciones completas. El foco es mostrar la implementación.
