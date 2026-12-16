# Proyecto Módulo 3: Búsqueda de Maximo

---

## Link YT

https://youtu.be/0N7Qfk63tfo


---

## Descripción del Proyecto

Programa desarrollado en lenguaje C con ensamblador para arquitectura x86-64 que compara el rendimiento de una función escrita en C puro (`maximo_c`) frente a su equivalente optimizada en ensamblador (`maximo_asm`) para encontrar el valor máximo dentro de un arreglo de 10,000,000 de enteros de 64 bits.

---

## Estructura del Código

- **`maximo_c(long long *arr, int n)`**: Implementación de referencia en C puro que recorre secuencialmente el arreglo mediante un ciclo `for` y evalúa cada elemento con una sentencia condicional `if (arr[i] > max)`.
- **`maximo_asm(long long *arr, int n)`**: Implementación en ensamblador *inline* utilizando sintaxis AT&T extendida:
  - `movq (%1), %0`: Inicializa el registro de salida (`%0`) con el primer elemento del arreglo (`arr[0]`).
  - `movq (%1, %%rcx, 8), %%rax`: Utiliza direccionamiento indexado escalado (`base + índice * 8 bytes`) para leer cada elemento `arr[i]` en una sola instrucción.
  - `cmpq %0, %%rax` y `cmovgq %%rax, %0`: Compara el elemento actual contra el máximo acumulado y actualiza el registro únicamente si es mayor, evitando saltos condicionales (*branch misprediction*).
- **`main()`**: Reserva memoria dinámica para 10 millones de elementos aleatorios, ejecuta ambas funciones midiendo su tiempo con `clock()`, verifica que los resultados coincidan y calcula el factor de aceleración (`tiempo_c / tiempo_asm`).

---

## Desarrollo

Se abrió Visual Studio Code en la carpeta del proyecto y se creó el archivo proyecto3_maximo.c tomando como base el stub de la Opción B (Búsqueda del Máximo en un Arreglo).

Se conservó la función maximo_c y la estructura de medición de tiempos en main para garantizar la validez de la prueba sobre 10,000,000 de elementos de 64 bits.

Dentro de maximo_asm se implementó el recorrido mediante ensamblador inline (asm volatile):

Se cargó arr[0] en el operando de salida (%0) como valor máximo inicial y se estableció el índice RCX en 1.

En cada iteración se utilizó direccionamiento indexado escalado (%1, %%rcx, 8) para acceder directamente al siguiente entero de 8 bytes.

Se reemplazó el salto condicional del if tradicional por cmpq seguido de cmovgq (Conditional Move if Greater), permitiendo actualizar el máximo sin interrumpir el pipeline de ejecución del procesador.

Se declararon explícitamente las restricciones de entrada/salida ("=&r", "r") y los registros modificados en la lista de clobbers (%rax, %rcx, cc, memory).

Desde CMD, ubicado en el directorio del proyecto, se compiló el programa con gcc -O0 proyecto3_maximo.c -o proyecto3_maximo.exe para evitar que el compilador alterara el código en C y así medir el rendimiento real frente a la rutina escrita en ensamblador.

Al ejecutar proyecto3_maximo.exe, se verificó que ambos algoritmos devolvieran exactamente el mismo valor máximo y se registró una aceleración superior a 3.82x en favor de la versión en ensamblador.

---

## Consola
<img width="422" height="140" alt="image" src="https://github.com/user-attachments/assets/fb7fca9b-f807-422b-919e-b822836cdc89" />
