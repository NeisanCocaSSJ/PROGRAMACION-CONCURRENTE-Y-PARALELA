#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define SIZE 10000     // Tamaño del arreglo
#define NUM_THREADS 5  // Número de hilos

// Estructura para almacenar los índices de inicio y fin de cada segmento
typedef struct {
    int inf, sup;
} indice;

// Variables globales
indice th_ranges[NUM_THREADS];  // Rango de índices para cada hilo
pthread_t threads[NUM_THREADS]; // Identificadores de los hilos
int suma_total = 0;             // Variable compartida para almacenar la suma total
int array[SIZE];                // Arreglo de 10,000 elementos

// Variables para el Quinto Algoritmo de Dekker
int turno = 0;                  // Turno para entrar a la sección crítica
int interesado[NUM_THREADS];    // Bandera para indicar si un hilo está interesado en entrar

/**
 * Función para entrar a la sección crítica usando el Quinto Algoritmo de Dekker.
 * @param id Identificador del hilo (0 a NUM_THREADS-1).
 */
void entrar_seccion_critica(int id) {
    interesado[id] = 1; // Indica que el hilo está interesado en entrar
    while (1) {
        int otro_hilo;
        for (otro_hilo = 0; otro_hilo < NUM_THREADS; otro_hilo++) {
            if (otro_hilo != id && interesado[otro_hilo]) {
                // Si otro hilo está interesado, espera
                if (turno != id) {
                    interesado[id] = 0; // Renuncia temporalmente
                    while (turno != id) {
                        // Espera activa
                    }
                    interesado[id] = 1; // Vuelve a indicar interés
                }
            }
        }
        break; // Sale del bucle cuando es su turno
    }
}

/**
 * Función para salir de la sección crítica.
 * @param id Identificador del hilo (0 a NUM_THREADS-1).
 */
void salir_seccion_critica(int id) {
    turno = (id + 1) % NUM_THREADS; // Pasa el turno al siguiente hilo
    interesado[id] = 0; // Indica que ya no está interesado
}

/**
 * Función que calcula la suma parcial de un segmento del arreglo.
 * @param arg Puntero a la estructura indice con los límites del segmento.
 */
void *calcular_suma(void *arg) {
    indice *ind1 = (indice *)(arg); // Conversión del argumento a estructura indice
    int suma_parcial = 0;
    
    // Suma los elementos dentro del rango asignado
    for (int i = ind1->inf; i < ind1->sup; i++) {
        suma_parcial += array[i];
    }
    
    // Entrar a la sección crítica para actualizar suma_total
    entrar_seccion_critica(ind1->inf / (SIZE / NUM_THREADS)); // Calcula el ID del hilo
    suma_total += suma_parcial;
    salir_seccion_critica(ind1->inf / (SIZE / NUM_THREADS)); // Sale de la sección crítica

    // Imprime la suma parcial calculada por el hilo
    printf("Suma parcial (%d - %d) = %d\n", ind1->inf, ind1->sup, suma_parcial);
    pthread_exit(NULL);
}

int main(void) {
    srand(time(NULL)); // Inicialización de la semilla para generación de números aleatorios
    
    // Llenado del arreglo con valores aleatorios entre 0 y 9
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 10;
    }
    
    // Asignación de los rangos para cada hilo
    for (int i = 0; i < NUM_THREADS; i++) {
        th_ranges[i].inf = (SIZE / NUM_THREADS) * i;
        th_ranges[i].sup = (SIZE / NUM_THREADS) * (i + 1);
    }
    
    // Inicialización de las banderas del Quinto Algoritmo de Dekker
    for (int i = 0; i < NUM_THREADS; i++) {
        interesado[i] = 0;
    }
    
    // Creación de los hilos para calcular las sumas parciales
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, calcular_suma, &th_ranges[i]);
    }
    
    // Esperar a que todos los hilos terminen
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Imprimir la suma total calculada
    printf("Suma total del arreglo: %d\n", suma_total);

    return 0;
}