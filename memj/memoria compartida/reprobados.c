#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>

#define MAX_LONGITUD 50 // Tamaño máximo de las cadenas

typedef struct
{
    int numRegistros;
    sem_t semaforoComienzo[6];           // Semáforos de comienzo
    sem_t semaforoEscritura[1];          // Semáforo de escritura
    char calificaciones[][MAX_LONGITUD]; // Arreglo de calificaciones y resultados
} DatosCompartidosExtendido;

int calcularReprobados(DatosCompartidosExtendido *memcomp)
{

    sem_wait(&memcomp->semaforoComienzo[5]);// Esperar a que el semáforo de comienzo esté disponible

    int reprobe = 0;
    for (int i = 0; i < memcomp->numRegistros; i++)
    {
        if (atof(memcomp->calificaciones[i]) < 5.0)
        {
            reprobe++;
        }
    }
    return reprobe;
}

int main()
{
    char resultado[50];
    key_t clave = ftok("datos.csv", 65);

    // Aquí debes usar el mismo tamaño que en el primer programa

    int shmid = shmget(clave, 0, 0666);
    if (shmid == -1)
    {
        perror("shmget");
        return 1;
    }

    void *memoria = shmat(shmid, NULL, 0);
    if (memoria == (void *)-1)
    {
        perror("shmat");
        return 1;
    }

    DatosCompartidosExtendido *memcomp = (DatosCompartidosExtendido *)memoria;

    // Si deseas ver las calificaciones antes de hacer los cálculos
    printf("Calificaciones cargadas:\n");
    for (int i = 0; i < memcomp->numRegistros; i++)
    {
        printf("%d: %s\n", i + 1, memcomp->calificaciones[i]);
    }

    // Calcular el maximo
    int promedio = calcularReprobados(memcomp);
    sprintf(resultado, "%d", promedio);
    sem_wait(&memcomp->semaforoEscritura[0]);
    strcpy(memcomp->calificaciones[memcomp->numRegistros + 5], resultado);
    printf("El total de reprobados es: %s", memcomp->calificaciones[memcomp->numRegistros + 5]);
    sem_post(&memcomp->semaforoEscritura[0]);
    sem_post(&memcomp->semaforoComienzo[0]);

    shmdt(memoria);

    return 0;
}
