#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <semaphore.h>

#define MAX_LONGITUD 50 // Se mantiene el tamaño máximo de las cadenas como 50
// El valor 5 se utiliza para el número de semáforos de comienzo
// El valor 1 se utiliza para el número de semáforos de escritura

typedef struct // estructura DatosCompartidosBase 
{
    int numRegistros;
    sem_t semaforoComienzo[6];  // Semáforos de comienzo
    sem_t semaforoEscritura[1]; // Semáforo de escritura
} DatosCompartidosBase;

typedef struct // Estructura DatosCompartidosExtendido 
{
    int numRegistros; // Numeri de calificaciones
    sem_t semaforoComienzo[6]; // Semáforos para iniciar calculos por ejemplo semaforoComienzo[1] para el promedio 
    sem_t semaforoEscritura[1];// Semáforo de escritura para controlar el acceso a la memoria compartida 
    char calificaciones[][MAX_LONGITUD]; // Arreglo de calificaciones y resultados
} DatosCompartidosExtendido; // Estructura extendida para incluir calificaciones

void recortar(char *str)// Función para recortar espacios en blanco al inicio y al final de una cadena 
                        // para evitar errores al leer las calificaciones
{
    if (!str)// si la cadena es nula, no hacer nada
        return;
    int i = 0, j = strlen(str) - 1;// se inicializan los índices i y j j como el último índice de la cadena
    while (isspace((unsigned char)str[i]))// Recorrer la cadena hasta encontrar el primer carácter no espacio
        i++;
    while (j >= 0 && isspace((unsigned char)str[j]))// Recorrer la cadena desde el final hasta encontrar el primer carácter no espacio
        j--;
    str[j + 1] = '\0';
    if (i > 0)
        memmove(str, str + i, strlen(str) + 1);
}

int contarLineasValidas(const char *nombreArchivo)
{
    FILE *archivo = fopen(nombreArchivo, "r");
    if (!archivo)
    {
        perror("Error al abrir el archivo");
        return -1;
    }
    int lineas = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), archivo))
    {
        char *coma = strchr(buffer, ',');
        if (coma && *(coma + 1) != '\n' && *(coma + 1) != '\0')
        {
            lineas++;
        }
    }
    fclose(archivo);
    return lineas;
}

int leerYAlmacenarCalificaciones(const char *nombreArchivo, DatosCompartidosExtendido *memcomp) // Función para leer y almacenar las calificaciones en la memoria compartida

    // Se utiliza el nombre del archivo y la estructura de datos compartidos extendida
    // para leer las calificaciones y almacenarlas en la memoria compartida    
{
    FILE *archivo = fopen(nombreArchivo, "r");// Abre el archivo en modo lectura
    if (!archivo)
    {
        perror("Error al abrir el archivo");
        return -1;
    }
    char buffer[256]; // Buffer para almacenar cada línea leída
    int indice = 0;// índice para almacenar las calificaciones
    while (fgets(buffer, sizeof(buffer), archivo) && indice < memcomp->numRegistros)// mientras haya lineas por leer y el indice sea menor que el numerp de registros
    {
        char *nombre = strtok(buffer, ",");// Separa la cadena en partes usando la coma como delimitador
        char *calificacion = strtok(NULL, "\n");// Separa la cadena en partes usando el salto de línea como delimitador
        if (!nombre || !calificacion)
            continue;
        recortar(calificacion);// Recorta los espacios en blanco al inicio y al final de la cadena
        strncpy(memcomp->calificaciones[indice], calificacion, MAX_LONGITUD - 1);// Copia la calificación a la memoria compartida
        memcomp->calificaciones[indice][MAX_LONGITUD - 1] = '\0';// Asegura que la cadena esté terminada en nulo
        indice++;
    }
    fclose(archivo);
    return 0;
}

void menu(DatosCompartidosExtendido *memcomp)// Función para mostrar el menú de opciones y manejar la interacción con el usuario 
// Se utiliza la estructura de datos compartidos extendida para acceder a las calificaciones y resultados
// y se utiliza un bucle infinito para mostrar el menú hasta que el usuario decida salir
// Se utiliza un semáforo para controlar el acceso a la memoria compartida y evitar condiciones de carrera
{
    int opcion;
    while (1)
    {
        printf("\n--- Menu de Opciones ---\n");
        printf("1. Calcular promedio\n");
        printf("2. Encontrar calificacion maxima\n");
        printf("3. Encontrar calificacion minima\n");
        printf("4. Contar aprobados\n");
        printf("5. Contar reprobados\n");
        printf("6. Mostrar todas las estadisticas\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion)// opciones de las calificaciones
        {
        case 0:
            printf("Saliendo...\n");
            return;
        case 1:
            sem_post(&memcomp->semaforoComienzo[1]);// Esperar a que el semáforo de comienzo esté disponible
            sem_post(&memcomp->semaforoEscritura[0]);// Esperar a que el semáforo de escritura esté disponible
            sem_wait(&memcomp->semaforoComienzo[0]); // Esperar a que el semáforo de escritura esté disponible

            printf("El promedio es: %s", memcomp->calificaciones[memcomp->numRegistros + 1]);// Imprimir el promedio despues de que el semáforo de escritura esté disponible

            break;
        case 2:
            sem_post(&memcomp->semaforoComienzo[2]);
            sem_post(&memcomp->semaforoEscritura[0]);
            sem_wait(&memcomp->semaforoComienzo[0]);

            printf("El maximo es: %s", memcomp->calificaciones[memcomp->numRegistros + 2]);
            break;
        case 3:
            sem_post(&memcomp->semaforoComienzo[3]);
            sem_post(&memcomp->semaforoEscritura[0]);
            sem_wait(&memcomp->semaforoComienzo[0]);

            printf("El minimo es: %s", memcomp->calificaciones[memcomp->numRegistros + 3]);
            break;
        case 4:
            sem_post(&memcomp->semaforoComienzo[4]);
            sem_post(&memcomp->semaforoEscritura[0]);
            sem_wait(&memcomp->semaforoComienzo[0]);

            printf("El total de aprobados es: %s", memcomp->calificaciones[memcomp->numRegistros + 4]);
            break;
        case 5:
            sem_post(&memcomp->semaforoComienzo[5]);
            sem_post(&memcomp->semaforoEscritura[0]);
            sem_wait(&memcomp->semaforoComienzo[0]);

            printf("El maximo es: %s", memcomp->calificaciones[memcomp->numRegistros + 5]);
            break;
        case 6:
            for (int i = 1; i < 6; i++)
            {
                sem_post(&memcomp->semaforoComienzo[i]);
            }
            sem_post(&memcomp->semaforoEscritura[0]);
            for (int i = 0; i < 5; i++)
            {
                sem_wait(&memcomp->semaforoComienzo[0]);
            }
            printf("El promedio es: %s \n", memcomp->calificaciones[memcomp->numRegistros + 1]);
            printf("El maximo es: %s \n", memcomp->calificaciones[memcomp->numRegistros + 2]);
            printf("El minimo es: %s \n", memcomp->calificaciones[memcomp->numRegistros + 3]);
            printf("El total de aprobados es: %s \n", memcomp->calificaciones[memcomp->numRegistros + 4]);
            printf("El total de reprobados es: %s \n", memcomp->calificaciones[memcomp->numRegistros + 5]);
            break;
        default:
            printf("Opcion invalida. Intente de nuevo.\n");
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Uso: %s <archivo.csv>\n", argv[0]);
        return 1;
    }

    int numRegistros = contarLineasValidas(argv[1]);
    if (numRegistros <= 0)
    {
        fprintf(stderr, "El archivo esta vacio o tiene formato invalido\n");
        return 1;
    }

    key_t clave = ftok("datos.csv", 65); // Generar clave para la memoria compartida para que el proceso hijo pueda acceder a ella con esta clave
    size_t tamano = sizeof(DatosCompartidosBase) + (numRegistros + 5) * MAX_LONGITUD; // Reservar espacio extra para resultados

    int shmid = shmget(clave, tamano, IPC_CREAT | 0666); // Crear segmento de memoria compartida 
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

    DatosCompartidosExtendido *memcomp = (DatosCompartidosExtendido *)memoria; // datos compartidos extendido es la estructura que contiene los semáforos y las calificaciones 
    // y es importante que el tamaño de la memoria compartida sea el mismo en todos los procesos 
    memcomp->numRegistros = numRegistros;

    // Inicializar semáforos de comienzo
    for (int i = 0; i < 5; i++)// desde 0 a 4 los semaforos de comienzo
    {
        sem_init(&memcomp->semaforoComienzo[i], 1, 0); // 
    }
    // Inicializar el semáforo de escritura
    sem_init(&memcomp->semaforoEscritura[0], 1, 0);

    if (leerYAlmacenarCalificaciones(argv[1], memcomp) != 0) // guarda las calificaciones en la memorua compartida
    {
        fprintf(stderr, "Error al leer calificaciones\n");
        shmdt(memoria);// Desvincular la memoria compartida 
        shmctl(shmid, IPC_RMID, NULL);// Eliminar el segmento de memoria compartida
        return 1;
    }

    printf("Calificaciones cargadas correctamente (%d registros):\n", numRegistros);
    for (int i = 0; i < numRegistros; i++)
    {
        printf("%d: %s\n", i + 1, memcomp->calificaciones[i]);
    }

    menu(memcomp);

    shmdt(memoria);
    shmctl(shmid, IPC_RMID, NULL);

    // para monitorizar el uso de memoria compartida
    sleep(10);
    return 0;
}
