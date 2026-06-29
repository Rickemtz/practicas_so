#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>

#define MAX_LONGITUD 50  // Tamaño máximo de las cadenas

typedef struct {
    int numRegistros; // Número de calificaciones
    sem_t semaforoComienzo[6];  // Semáforos de comienzo
    sem_t semaforoEscritura[1];  // Semáforo de escritura
    char calificaciones[][MAX_LONGITUD];  // Arreglo de calificaciones y resultados
} DatosCompartidosExtendido;

float calcularPromedio(DatosCompartidosExtendido *memcomp) {// Función para calcular el promedio de las calificaciones
    
    sem_wait(&memcomp->semaforoComienzo[1]);// Esperar a que el semáforo de comienzo esté disponible
    
    float suma = 0.0;// Inicializar la suma a 0
    for (int i = 0; i < memcomp->numRegistros; i++) {// Recorrer todas las calificaciones
        // Convertimos cada calificación de cadena a un número flotante
        suma += atof(memcomp->calificaciones[i]);// Sumar la calificación convertida a la suma total
    }
    return suma / memcomp->numRegistros;// calcular el promedio dividiendo la suma total entre el número de registros
}

int main() {
    char resultado[50];// Arreglo para almacenar el resultado
    key_t clave = ftok("datos.csv", 65);// Generar clave para la memoria compartida

    // Aquí debes usar el mismo tamaño que en el primer programa
    int shmid = shmget(clave,0, 0666);// Crear segmento de memoria compartida
    if (shmid == -1) {// Verificar si hubo un error al crear el segmento
        perror("shmget");
        return 1;//exit con error
    }

    void *memoria = shmat(shmid, NULL, 0);// Adjuntar el segmento de memoria compartida 
    if (memoria == (void *)-1) {// en caso de error
        perror("shmat");
        return 1;// exit con error
    }

    DatosCompartidosExtendido *memcomp = (DatosCompartidosExtendido *)memoria;// Datos compartidos extendido es la estructura que contiene los semáforos y las calificaciones 
    //que ocuparemos para calcular el promedio
    // y es importante que el tamaño de la memoria compartida sea el mismo en todos los procesos

    // para ver las calificaciones antes de hacer los cálculos
    printf("Calificaciones cargadas:\n");
    for (int i = 0; i < memcomp->numRegistros; i++) {
        printf("%d: %s\n", i + 1, memcomp->calificaciones[i]);
    }

    // Calcular el promedio
    float promedio = calcularPromedio(memcomp);
    sprintf(resultado,"%.2f",promedio);
    sem_wait(&memcomp->semaforoEscritura[0]);
    strcpy(memcomp->calificaciones[memcomp->numRegistros+1],resultado);
    printf("El promedio de las calificaciones es: %s", memcomp->calificaciones[memcomp->numRegistros+1]);
    sem_post(&memcomp->semaforoEscritura[0]);
    sem_post(&memcomp->semaforoComienzo[0]);

    shmdt(memoria);

    return 0;
}
