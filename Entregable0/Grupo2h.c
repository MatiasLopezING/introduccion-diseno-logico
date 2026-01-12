/* EJERCICIO H */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

//RANGOS ENTEROS CODIFICADOS EN PUNTO FIJO/
#define ERROR_RANGO -999
#define MIN_Q78   -32768
#define MAX_Q78   32767
#define MIN_Q015  -32768   //-1
#define MAX_Q015  32767    //0.999969482
#define MIN_Q715  -2147483648  //Min valor y
#define MAX_Q715   2147483647  //Max valor y

static void print_q_decimal(int64_t value, int frac_bits, int frac_digits) {
    int negative = value < 0;
    uint64_t mag = (uint64_t)(negative ? -value : value);

    uint64_t integer_part = mag >> frac_bits;
    uint64_t frac_mask = (frac_bits >= 64) ? UINT64_MAX : ((1ULL << frac_bits) - 1ULL);
    uint64_t frac_raw = mag & frac_mask;

    uint64_t scale = 1;
    for (int i = 0; i < frac_digits; i++) scale *= 10ULL;

    uint64_t frac_dec = (frac_raw * scale) >> frac_bits;
    printf("%s%llu.%0*llu", negative ? "-" : "", (unsigned long long)integer_part, frac_digits, (unsigned long long)frac_dec);
}

static int is_digit(char c) {
    return c >= '0' && c <= '9';
}

static int validate_decimal_format(const char *s) {
    if (s == NULL || *s == '\0') return 0;
    int i = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    int saw_digit = 0;
    while (is_digit(s[i])) {
        saw_digit = 1;
        i++;
    }
    if (s[i] == '.') {
        i++;
        while (is_digit(s[i])) {
            saw_digit = 1;
            i++;
        }
    }
    return saw_digit && s[i] == '\0';
}

// Función para validar el rango de m (Q(0,15))
int validar_m(int m) {
    if (m<MIN_Q015 || m > MAX_Q015){
        return ERROR_RANGO;
    }

    return m;
}

// Función para validar el rango de b (Q(7,8))
int validar_b(int b) {
       if (b<MIN_Q78 || b > MAX_Q78){
        return ERROR_RANGO;
    }

    return b;
}

// Función para convertir un string a número de punto fijo Q(0,15)
int convertir_a_q015(char str[]) {
    if (!validate_decimal_format(str)) {
        return ERROR_RANGO;
    }
    int i = 0, negativo = 0;
    if (str[0] == '-') { //Si el primer dato del vector es -
        negativo = 1;
        i=1;
    }
    else if (str[0]=='+'){
        i=1;
    }

    int parte_entera = 0;
    while (str[i] != '.' && str[i] != '\0') {
        parte_entera = parte_entera * 10 + (str[i] - '0');
        i++;
    }

    int parte_decimal = 0;
    int decimales = 0;
    int escala = 1;

    if (str[i] == '.') {
        i++;
        while (str[i] != '\0' && decimales < 5) {  // Limitar a 5 decimales
            parte_decimal = parte_decimal * 10 + (str[i] - '0');
            escala *= 10;
            i++;
            decimales++;
        }
    }

    // Cálculo en Q(0,15)
    int valor = ((parte_entera * 32768) + (parte_decimal * 32768) / escala);


    if (negativo) valor = -valor;

    return valor;
}

// Función para convertir un string a número de punto fijo Q(7,8)
int convertir_a_q78(char str[]) {
    if (!validate_decimal_format(str)) {
        return ERROR_RANGO;
    }
    int i = 0, negativo = 0;
    if (str[0] == '-') { // Si el primer dato del vector es '-'
        negativo = 1;    // negativo = 1
        i = 1;           // Nos movemos al siguiente carácter
    }
    else if (str[0] == '+') {
        i = 1;
    }

    int parte_entera = 0;
    // Busco los números para la parte entera hasta el punto '.'
    while (str[i] != '.' && str[i] != '\0') {
        parte_entera = parte_entera * 10 + (str[i] - '0');
        i++;
    }

    int parte_decimal = 0;
    int decimales = 0;

    if (str[i] == '.') {
        i++; // Saltamos el punto
        while (str[i] != '\0' && decimales < 8) {  // Solo tomamos hasta 8 decimales
            parte_decimal = parte_decimal * 10 + (str[i] - '0');
            i++;
            decimales++;
        }
        // Completar con ceros si hay menos de 8 decimales
        while (decimales < 8) {
            parte_decimal *= 10;
            decimales++;
        }
    }

    // Ajustamos la parte decimal multiplicando por 256 para que quepa en 8 bits
    int valor = (parte_entera << 8) + ((parte_decimal * 256) / 100000000);

    // Si el número es negativo, aplicamos el signo
    if (negativo) {
        valor = -valor;
    }
    return valor;
}

int convertir_a_q715(char str[]) {
    if (!validate_decimal_format(str)) {
        return ERROR_RANGO;
    }
    int i = 0, negativo = 0;
    if (str[0] == '-') {
        negativo = 1;
        i = 1;
    }
    else if (str[0] == '+') {
        i = 1;
    }

    int parte_entera = 0;
    while (str[i] != '.' && str[i] != '\0') {
        parte_entera = parte_entera * 10 + (str[i] - '0');
        i++;
    }

    int parte_decimal = 0;
    int escala = 1;
    if (str[i] == '.') {
        i++;
        while (str[i] != '\0') {
            parte_decimal = parte_decimal * 10 + (str[i] - '0');
            escala *= 10;
            i++;
        }
    }

    // Convertir a punto fijo Q(7,15)
    int valor = parte_entera * 32768;
    valor += (parte_decimal * 32768) / escala;

    if (negativo) {
        valor = -valor;
    }

    return valor;
}

/*int convertir_a_q715(char str[]) {
    int i = 0, negativo = 0;
    if (str[0] == '-') { //Si el primer dato del vector es -
        negativo = 1;    //negativo = 1
        i=1;
    }

    int parte_entera = 0;
    // Busco numeros para la parte entera hasta el .
    while (str[i] != '.' && str[i] != '\0') {
        parte_entera = parte_entera * 10 + (str[i] - '0');
        i++;
    }

    int parte_decimal = 0;
    int decimales = 0;
    int escala=1;

    if (str[i] == '.') {
        i++;
        while (str[i] != '\0' && decimales < 15) {
            parte_decimal = parte_decimal * 10 + (str[i] - '0');
            escala*=10;
            i++;
            decimales++;
        }
        // completar con ceros si hay menos de 4 decimales
        while (decimales < 15) {
            parte_decimal *= 10;
            decimales++;
        }
    }


    int valor = ((parte_entera * 32768) + (parte_decimal * 32768) / escala);
    if (negativo) {
        valor = -valor;
    }
    printf("VALOR PF %d\n",valor);
    printf("---------------------------------------------------\n");
    return valor;
}*/

int validar_x(int valor_x, int64_t x_min_q, int64_t x_max_q) {
    if (valor_x < x_min_q || valor_x > x_max_q) {
        return ERROR_RANGO;
    }
    return valor_x;
}

// Función que calcula el rango de x según los valores de m, b y el rango de y
/*void calcular_rango_x(int valor_m, int valor_b,double *x_min,double *x_max) {
    // Calculamos el rango de x a partir del rango de y:
    // Para obtener el rango de x:
    // y_min = m * x_min + b  => x_min = (y_min - b) / m
    // x_min y x_max deben estar dentro de los límites de Q(7,15)

    *x_min = (double)(MIN_Q715 - valor_b) / valor_m;  // x_min
    *x_max = (double)(MAX_Q715 - valor_b) / valor_m;  // x_max

    double decimal_x_min = (double)(*x_min) / 32768.0;
    double decimal_x_max = (double)(*x_max) / 32768.0;

printf("Rango a de x (en decimal) es: %f <= x <= %f\n", decimal_x_min, decimal_x_max);

}
*/



int main() {
//---------------------------------------------------------------------/
    char str[20];

    //Ingreso, convierto y compruebo el valor de m
    printf("Ingrese valor de m: ");
    scanf("%s", str);

    int valor_m = convertir_a_q015(str);
    if (valor_m == ERROR_RANGO) {
        printf("ERROR. Formato de m inválido.");
        return 0;
    }
    if(validar_m(valor_m)==ERROR_RANGO) { //Si esta fuera de rango (if invierte)
        printf("ERROR. Valor de m fuera del rango.");
        return 0;
    };

    //Ingreso, convierto y compruebo el valor de b
    printf("Ingrese valor de b: ");
    scanf("%s", str);

    int valor_b = convertir_a_q78(str);
    if (valor_b == ERROR_RANGO) {
        printf("ERROR. Formato de b inválido.");
        return 0;
    }
    if(validar_b(valor_b)==ERROR_RANGO) { //Si esta fuera de rango (if invierte)
        printf("ERROR. Valor de b fuera del rango.");
        return 0;
    };

    // valor_b y valor_m están en Q(7,15)
    int64_t b = valor_b; // asegurar 64 bits
    int64_t m = valor_m;

   // Calcular en Q(7,15): x = (y - b) / m  --> usamos min y max de y para obtener rango de x
    int64_t x_min_q = (MIN_Q715 - b) / m;
    int64_t x_max_q = (MAX_Q715 - b) / m;

    // Asegurar orden correcto si m es negativo
    if (x_min_q > x_max_q) {
        int64_t temp = x_min_q;
        x_min_q = x_max_q;
        x_max_q = temp;
    }

    // Mostrar el rango
    printf("Rango a de x (en punto fijo) es: %ld <= x <= %ld\n", x_min_q, x_max_q);
    printf("Rango a de x (en decimal) es: ");
    print_q_decimal(x_min_q, 15, 5);
    printf(" <= x <= ");
    print_q_decimal(x_max_q, 15, 5);
    printf("\n");

    // Ingreso, convierto y compruebo el valor de x3
    printf("Ingrese valor de x: ");
    scanf("%s", str);

    int valor_x = convertir_a_q715(str);  // Conversión a Q(7,15)
    if (valor_x == ERROR_RANGO) {
        printf("ERROR. Formato de x inválido.");
        return 0;
    }
    if(validar_x(valor_x,x_min_q,x_max_q)==ERROR_RANGO) { //Si esta fuera de rango (if invierte)
        printf("ERROR. Valor de x fuera del rango.");
        return 0;
    };
    // Imprimir representaciones en punto fijo para m, b, x
    printf("m en punto fijo Q(0,15) en hexadecimal: 0x%04X\n", valor_m);
    printf("b en punto fijo Q(7,8) en hexadecimal: 0x%04X\n", valor_b);
    printf("x en punto fijo Q(7,15) en hexadecimal: 0x%04X\n", valor_x);

   /* CALCULO VIEJO
   // Calcular y usando la fórmula de la recta: y = m * x + b
    int64_t valor_y = (((int64_t)(valor_m * valor_x)>>15) + valor_b);  // Operación en punto fijo

    // Aquí estamos desplazando a la derecha para obtener el valor en punto fijo Q(7,15)

    printf("y en punto fijo Q(7,15) en hexadecimal: 0x%04X\n", valor_y);
    // Convertir el valor de y a decimal para mostrarlo
    double y_decimal = (double)valor_y/32768.0;
    printf("y en decimal: %f\n",y_decimal);  // Convertir a decimal
    */

    // Convertir b de Q(7,8) a Q(7,15)
    int64_t b_q715 = (int64_t)valor_b << 7;
    int64_t mxb = (((int64_t)valor_m * valor_x) >> 15);
    // Calcular y usando la fórmula de la recta: y = m * x + b
    int64_t valor_y = mxb + b_q715;

    // Mostrar resultados
    printf("y en punto fijo Q(7,15) en hexadecimal: 0x%04lX\n", valor_y);
    printf("y en decimal: ");
    print_q_decimal(valor_y, 15, 5);
    printf("\n");
    return 0;
}