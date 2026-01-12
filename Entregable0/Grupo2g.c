/*g. Escriba otro programa que dado un número expresado en punto fijo de 16
bits Q(7,8) exprese el valor decimal equivalente eee.ffff. La entrada debe ser
un numero hexadecimal expresado en la forma 0xHHHH que debe ser
validada0
*/
#include <stdio.h>
#include <stdint.h>

static void print_q78_decimal(int16_t raw) {
    int negative = raw < 0;
    uint16_t magnitude = (uint16_t)(negative ? (uint16_t)(-raw) : (uint16_t)raw);

    int integer_part = (int)(magnitude >> 8);
    int frac_raw = (int)(magnitude & 0xFF);
    int frac_4 = (frac_raw * 10000) / 256;

    printf("%s%d.%04d\n", negative ? "-" : "", integer_part, frac_4);
}

int main() {
    char entrada[8]; // Almacena la entrada en formato "0xHHHH"
    int16_t valor_punto_fijo; // Número en Q(7,8)
    int parte_entera, parte_fraccion; // Para almacenar la salida en enteros
    
    //       rango 
    //decimal:     [−128 a 127.99609375]  
    //hexadecimal: [0𝑥8000 a 0𝑥7𝐹𝐹𝐹] 
    //CA2:         [1000 0000 0000 0000  a  0111 1111 1111 1111]

    int16_t maximo = (int16_t)0x7FFF; // 32767 en decimal
    int16_t minimo = (int16_t)0x8000; // -32768 en decimal

    // Validar la entrada en hexadecimal
    int entrada_valida = 0;
    while (!entrada_valida) {
        printf("Ingrese un número hexadecimal (formato 0xHHHH): ");
        scanf("%7s", entrada);

        // Validar formato
        if (!(entrada[0] == '0' && (entrada[1] == 'x' || entrada[1] == 'X'))) {
            printf("Error: Formato incorrecto. Debe ser 0xHHHH.\n");
            continue;
        }
        
        // Intentar leer el número hexadecimal
        if (sscanf(entrada, "%hx", (uint16_t*)&valor_punto_fijo) != 1) {
            printf("Error: Entrada no válida.\n");
            continue;
        }

        // Verificar rango permitido
        if (valor_punto_fijo < minimo || valor_punto_fijo > maximo) {
            printf("Error: Valor fuera del rango permitido (0x8000 a 0x7FFF).\n");
            continue;
        }

        entrada_valida = 1;
    }

    // Mostrar resultado
    printf("Valor hexadecimal ingresado: %s\n", entrada);
    printf("Valor decimal equivalente: ");
    print_q78_decimal(valor_punto_fijo);

    return 0;
}