# Entregable 0 — Punto fijo (C)

Implementación en C de conversión y operaciones en punto fijo.

## Archivos

- `Grupo2f.c`: convierte un decimal con formato `±eee.ffff` a Q(7,8) (16 bits) y lo muestra como `0xHHHH`.
- `Grupo2g.c`: toma una entrada `0xHHHH` (Q(7,8)) y muestra el decimal equivalente `eee.ffff`.
- `Grupo2h.c`: ingresa `m`, `b`, `x` en decimal, muestra sus representaciones en punto fijo (hex) y calcula `y = m*x + b` en punto fijo.

## Compilar

```bash
gcc -std=c11 -Wall -Wextra -O2 Grupo2f.c -o Grupo2f
gcc -std=c11 -Wall -Wextra -O2 Grupo2g.c -o Grupo2g
gcc -std=c11 -Wall -Wextra -O2 Grupo2h.c -o Grupo2h
```

## Notas

- No se usan `float`/`double` ni funciones de `math.h`.
- Las impresiones “decimales” se generan desde el punto fijo (escala por potencia de 10).
