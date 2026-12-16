// ============================================================================
// PROYECTO MÓDULO 3: ACELERADOR DE FUNCIONES
// Problema: Búsqueda del Máximo en un Arreglo
// ============================================================================
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10000000 // 10 millones de elementos

// ----------------------------------------------------------------------------
// VERSIÓN EN C PURO (NO MODIFICAR)
// ----------------------------------------------------------------------------
long long maximo_c(long long *arr, int n) {
    long long max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// ----------------------------------------------------------------------------
// VERSIÓN EN ENSAMBLADOR INLINE (IMPLEMENTADA)
// ----------------------------------------------------------------------------
long long maximo_asm(long long *arr, int n) {
    long long max = 0;
    asm volatile (
        // %0 = max (salida)
        // %1 = arr (puntero al arreglo de 64 bits)
        // %2 = n   (cantidad de elementos)

        "movq (%1), %0\n\t"          // max = arr[0] (primer elemento como máximo inicial)
        "movq $1, %%rcx\n\t"         // rcx = 1 (índice i = 1)
        "cmpq %2, %%rcx\n\t"         // Verificar si n <= 1
        "jge 2f\n\t"                 // Si rcx >= n, terminar

        "1:\n\t"                     // Inicio del bucle
        "movq (%1, %%rcx, 8), %%rax\n\t" // rax = arr[i] (desplazamiento: base + rcx * 8 bytes)
        "cmpq %0, %%rax\n\t"         // Comparar arr[i] con max
        "cmovgq %%rax, %0\n\t"       // Si arr[i] > max, max = arr[i] (sin salto condicional)
        "incq %%rcx\n\t"             // i++
        "cmpq %2, %%rcx\n\t"         // Comparar i con n
        "jl 1b\n\t"                  // Si i < n, repetir bucle

        "2:\n\t"                     // Fin del procedimiento
        : "=&r" (max)                // Salida: max (earlyclobber para no compartir registro con entradas)
        : "r" (arr), "r" ((long long)n) // Entradas: arr, n
        : "%rax", "%rcx", "cc", "memory" // Clobbers: registros y banderas modificados
    );
    return max;
}

// ----------------------------------------------------------------------------
// FUNCIÓN PRINCIPAL (NO MODIFICAR)
// ----------------------------------------------------------------------------
int main() {
    srand(42);
    long long *arr = (long long*)malloc(N * sizeof(long long));
    for (int i = 0; i < N; i++) {
        arr[i] = rand() % 1000000;
    }

    clock_t inicio = clock();
    long long max_c = maximo_c(arr, N);
    clock_t fin = clock();
    double tiempo_c = (double)(fin - inicio) / CLOCKS_PER_SEC;

    inicio = clock();
    long long max_asm = maximo_asm(arr, N);
    fin = clock();
    double tiempo_asm = (double)(fin - inicio) / CLOCKS_PER_SEC;

    printf("Maximo en C:   %lld\n", max_c);
    printf("Maximo en ASM: %lld\n", max_asm);

    if (max_c == max_asm) {
        printf("Los resultados coinciden.\n");
    } else {
        printf("ERROR: Los resultados NO coinciden.\n");
    }

    printf("\nTiempo en C:   %.4f s\n", tiempo_c);
    printf("Tiempo en ASM: %.4f s\n", tiempo_asm);
    printf("Mejora:        %.2fx\n", tiempo_c / tiempo_asm);

    free(arr);
    return 0;
}