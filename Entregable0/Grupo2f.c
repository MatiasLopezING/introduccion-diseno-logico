#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// Definimos máximos para los 7 bits de la parte entera
#define MAX_ENTERO 127
#define MIN_ENTERO -128
// Definimos maximos para los 8 bits de la parte fraccionaria 
#define MAX_FRACCION 255
#define MIN_FRACCION 0

int main() {
    char entrada[10]; // Limitamos el tamaño para evitar desbordamientos
    int entero = 0, fraccion = 0, i = 0;
    bool negativo = false, tienePunto = false;

    printf("Ingrese un número en formato +-eee.ffff: ");
    scanf("%9s", entrada);

    // Verificar si el número es negativo
    if (entrada[0] == '-') {
        negativo = true;
        i++;
    } else if (entrada[0] == '+') {
        i++;
    }

    // Convertir la parte entera
    for (; entrada[i] >= '0' && entrada[i] <= '9'; i++) {
        entero = entero * 10 + (entrada[i] - '0');
    }

    if (negativo) {
        entero = -entero;
    }

    // Verificamos si la parte entera está en el rango permitido
    if (entero < MIN_ENTERO || entero > MAX_ENTERO) {
        printf("Error: Número fuera del rango representable.\n");
        return 1;
    }

    // Convertir la parte fraccionaria
    int factor = 1;
    if (entrada[i] == '.') {
        tienePunto = true;
        i++;
        for (; entrada[i] >= '0' && entrada[i] <= '9';i++) {
            fraccion = fraccion * 10 + (entrada[i] - '0');
            factor *= 10;
        }
    }
    
    // Convertimos la fracción a rango Q(7,8)
    int Q8 = fraccion * 256 / factor;

    if (Q8 < MIN_FRACCION || Q8 > MAX_FRACCION) {
        printf("Error: Parte fraccionaria fuera del rango representable.\n");
        return 1;
    }

    // Convertimos a formato Q(7,8)
    int q7_8 = (entero << 8) | Q8 ;

    // Imprimimos el resultado en formato hexadecimal
    printf("Número en formato Q(7,8) hexadecimal: 0x%04X\n", (unsigned short)q7_8);
    
    return 0;
}