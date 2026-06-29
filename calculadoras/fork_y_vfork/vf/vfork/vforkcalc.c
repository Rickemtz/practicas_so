/*
 *Práctica 1.- Creación y monitoreo de procesos
 * Versión vfork - Procesos
 *
 * Autor: Erick Ricardor Martínez Martínez
 * Modificado para usar vfork
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

// Prototipos de funciones
void operacion_suma(float *calificaciones, int total);
void operacion_resta(float *calificaciones, int total);
void operacion_multiplicacion(float *calificaciones, int total);
void operacion_division(float *calificaciones, int total);
void operacion_modulo(float *calificaciones, int total);
void mostrar_menu();
void dormir_proceso(const char *nombre_operacion);
int contar_lineas_validas(FILE *archivo);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Uso: %s <archivo.csv>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *archivo = fopen(argv[1], "r");
    if (!archivo)
    {
        perror("Error al abrir archivo");
        exit(EXIT_FAILURE);
    }

    int num_lineas = contar_lineas_validas(archivo);
    if (num_lineas == 0)
    {
        printf("Archivo vacío o inválido\n");
        fclose(archivo);
        exit(EXIT_FAILURE);
    }

    float *calificaciones = malloc(num_lineas * sizeof(float));
    if (!calificaciones)
    {
        perror("Error al asignar memoria");
        fclose(archivo);
        exit(EXIT_FAILURE);
    }

    char linea[100];
    int indice = 0;
    while (fgets(linea, sizeof(linea), archivo) && indice < num_lineas)
    {
        char *nombre = strtok(linea, ",");
        char *calif = strtok(NULL, ",");

        if (calif)
        {
            calificaciones[indice++] = atof(calif);
        }
    }
    fclose(archivo);

    mostrar_menu();

    int opcion;
    scanf("%d", &opcion);

    pid_t pid;
    int procesos_creados = 0;

    // Cambio principal: uso de vfork y _exit
    switch (opcion)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        pid = vfork(); // Cambio a vfork
        if (pid == 0)
        {
            switch (opcion)
            {
            case 1:
                operacion_suma(calificaciones, num_lineas);
                break;
            case 2:
                operacion_resta(calificaciones, num_lineas);
                break;
            case 3:
                operacion_multiplicacion(calificaciones, num_lineas);
                break;
            case 4:
                operacion_division(calificaciones, num_lineas);
                break;
            case 5:
                operacion_modulo(calificaciones, num_lineas);
                break;
            }
            _exit(EXIT_SUCCESS); // Cambio a _exit
        }
        procesos_creados = 1;
        break;

    case 6:
        for (int i = 0; i < 5; i++)
        {
            pid = vfork(); // Cambio a vfork
            if (pid == 0)
            {
                switch (i)
                {
                case 0:
                    operacion_suma(calificaciones, num_lineas);
                    break;
                case 1:
                    operacion_resta(calificaciones, num_lineas);
                    break;
                case 2:
                    operacion_multiplicacion(calificaciones, num_lineas);
                    break;
                case 3:
                    operacion_division(calificaciones, num_lineas);
                    break;
                case 4:
                    operacion_modulo(calificaciones, num_lineas);
                    break;
                }
                _exit(EXIT_SUCCESS); // Cambio a _exit
            }
            procesos_creados++;
        }
        break;

    default:
        printf("Opción inválida!\n");
        free(calificaciones);
        exit(EXIT_FAILURE);
    }

    printf("\n[Padre] PID: %d\n", getpid());
    printf("Procesos creados: %d\n", procesos_creados);
    printf("Durmiendo 15 segundos para monitoreo...\n");
    sleep(15);

    while (wait(NULL) > 0)
        ;

    free(calificaciones);
    return 0;
}

// Resto de funciones sin cambios
int contar_lineas_validas(FILE *archivo)
{
    int contador = 0;
    char linea[100];

    while (fgets(linea, sizeof(linea), archivo))
    {
        char *nombre = strtok(linea, ",");
        char *calif = strtok(NULL, ",");

        if (calif != NULL)
            contador++;
    }

    rewind(archivo);
    return contador;
}

void dormir_proceso(const char *nombre_operacion)
{
    printf("[%s] PID: %d - ZzZzZZzZzZzzzzzZ 15 segundos\n", nombre_operacion, getpid());
    sleep(15);
}

void mostrar_menu()
{
    printf("\n=== BIENVENIDO A PROC_CALC ===\n");
    printf("\n=== MENÚ DE OPERACIONES ===\n");
    printf("1. Suma de calificaciones\n");
    printf("2. Resta de calificaciones\n");
    printf("3. Multiplicación de calificaciones\n");
    printf("4. División de calificaciones\n");
    printf("5. Módulo de calificaciones\n");
    printf("6. Todas las operaciones\n");
    printf("Seleccione una opción: ");
}

// Operaciones (sin cambios)
void operacion_suma(float *calificaciones, int total)
{
    float resultado = 0;
    for (int i = 0; i < total; i++)
        resultado += calificaciones[i];
    printf("\n[Suma] PID: %d\nResultado: %.2f\n", getpid(), resultado);
    dormir_proceso("Suma");
}

void operacion_resta(float *calificaciones, int total)
{
    if (total == 0)
        _exit(EXIT_FAILURE);
    float resultado = calificaciones[0];
    for (int i = 1; i < total; i++)
        resultado -= calificaciones[i];
    printf("\n[Resta] PID: %d\nResultado: %.2f\n", getpid(), resultado);
    dormir_proceso("Resta");
}

void operacion_multiplicacion(float *calificaciones, int total)
{
    float resultado = 1;
    for (int i = 0; i < total; i++)
        resultado *= calificaciones[i];
    printf("\n[Multiplicación] PID: %d\nResultado: %.2f\n", getpid(), resultado);
    dormir_proceso("Multiplicación");
}

void operacion_division(float *calificaciones, int total)
{
    if (total == 0 || calificaciones[0] == 0)
        _exit(EXIT_FAILURE);
    float resultado = calificaciones[0];
    for (int i = 1; i < total; i++)
    {
        if (calificaciones[i] == 0)
            _exit(EXIT_FAILURE);
        resultado /= calificaciones[i];
    }
    printf("\n[División] PID: %d\nResultado: %.2f\n", getpid(), resultado);
    dormir_proceso("División");
}

void operacion_modulo(float *calificaciones, int total)
{
    if (total == 0)
        _exit(EXIT_FAILURE);
    int resultado = (int)calificaciones[0];
    for (int i = 1; i < total; i++)
    {
        if ((int)calificaciones[i] == 0)
            _exit(EXIT_FAILURE);
        resultado %= (int)calificaciones[i];
    }
    printf("\n[Módulo] PID: %d\nResultado: %d\n", getpid(), resultado);
    dormir_proceso("Módulo");
}