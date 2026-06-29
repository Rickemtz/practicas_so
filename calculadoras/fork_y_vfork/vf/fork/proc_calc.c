/*
 *Práctica 1.- Creación y monitoreo de procesos
 * Versión Fork - Procesos
 *
 * Autor: Erick Ricardor Martínez Martínez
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
    if (argc != 2) // Verificación de argumentos
    {
        fprintf(stderr, "Uso: %s <archivo.csv>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Apertura del archivo en modo lectura
    FILE *archivo = fopen(argv[1], "r");
    if (!archivo)
    {
        perror("Error al abrir archivo");
        exit(EXIT_FAILURE);
    }

    // Contar líneas 
    int num_lineas = contar_lineas_validas(archivo);// Contar líneas válidas que en este caso son las calificaciones
    if (num_lineas == 0)// si hay líneas inválidas o el archivo está vacío entonces
    {
        printf("Archivo vacío o inválido\n");
        fclose(archivo);
        exit(EXIT_FAILURE);// salir del programa
    }

    // Asignación única de memoria con el tamaño exacto ya ya no redimenciona a lo tondo :D
    float *calificaciones = malloc(num_lineas * sizeof(float));// asignar memoria para las calificaciones con el tamaño obtenido de contar_lineas_validas
    if (!calificaciones)// erro de asignación de memoria
    {
        perror("Error al asignar memoria");
        fclose(archivo);
        exit(EXIT_FAILURE);
    }

    //Lectura directa de calificaciones 
    char linea[100];
    int indice = 0;
    while (fgets(linea, sizeof(linea), archivo) && indice < num_lineas) // Leer linea por linea y el indice no exeda el numero de lineas
    {
        char *nombre = strtok(linea, ","); // Dividir por coma
        char *calif = strtok(NULL, ",");   // Obtener calificación

        if (calif) // Si existe calificación válida
        {
            calificaciones[indice++] = atof(calif); // Convertir a float y almacenar, las almacena en el arreglo calif
        }
    }
    fclose(archivo); // Cierre seguro del archivo

    mostrar_menu(); // Mostrar interfaz de usuario

    int opcion;
    scanf("%d", &opcion); // Capturar selección

    pid_t pid;
    int procesos_creados = 0;

    // Gestión de procesos según opción
    switch (opcion)
    {
    case 1: // Operaciones individuales
    case 2:
    case 3:
    case 4:
    case 5:
        pid = fork();
        if (pid == 0) // Ejecución en hijo
        {
            switch (opcion) // Selección de operación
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
            exit(EXIT_SUCCESS); // Finalización segura del hijo
        }
        procesos_creados = 1;
        break;

    case 6:                         // Todas las operaciones
        for (int i = 0; i < 5; i++) // Crear 5 procesos hijos
        {
            pid = fork();
            if (pid == 0)
            {
                switch (i) // Asignar operación por índice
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
                exit(EXIT_SUCCESS);
            }
            procesos_creados++;
        }
        break;

    default: // Opción inválida
        printf("Opción inválida!\n");
        free(calificaciones);//liberar memoria
        exit(EXIT_FAILURE);
    }

    // Monitoreo de procesos padre
    printf("\n[Padre] PID: %d\n", getpid());
    printf("Procesos creados: %d\n", procesos_creados);
    printf("Durmiendo 15 segundos para monitoreo...\n");
    sleep(15); // Tiempo para monitorear procesos

    while (wait(NULL) > 0)// Esperar a que terminen los hijos 
        ; 

    free(calificaciones); // Liberación final de memoria
    return 0;// importante ya que si no se pone el compilador no sabe que el programa terminó correctamente
    // Fin del programa
}

/************************************************************
 * Función contar_lineas_validas
 *          Cuenta líneas con formato válido en el archivo
 * Parámetros
 *   - archivo: Puntero al archivo abierto
 * Regresa el número de líneas válidas
 ************************************************************/
int contar_lineas_validas(FILE *archivo)// recibe un puntero al archivo 
{
    int contador = 0;// contador de líneas 
    char linea[100];// buffer para leer líneas

    while (fgets(linea, sizeof(linea), archivo)) // Leer línea por línea
    {
        char *nombre = strtok(linea, ","); // Buscar primera coma
        char *calif = strtok(NULL, ",");   // Buscar segunda parte

        if (calif != NULL)
            contador++; // Contar solo si tiene calificación
    }

    rewind(archivo); // Reiniciar puntero al inicio del archivo
    return contador;
}
// Función para dormir el proceso
// Recibe el nombre de la operación para mostrar en consola
// y duerme el proceso por 15 segundos para qeu se monitoree
void dormir_proceso(const char *nombre_operacion)
{
    printf("[%s] PID: %d - ZzZzZZzZzZzzzzzZ 15 segundos\n", nombre_operacion, getpid());
    sleep(15);
}

// Operaciones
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
        exit(EXIT_FAILURE);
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
        exit(EXIT_FAILURE);
    float resultado = calificaciones[0];
    for (int i = 1; i < total; i++)
    {
        if (calificaciones[i] == 0)
            exit(EXIT_FAILURE);
        resultado /= calificaciones[i];
    }
    printf("\n[División] PID: %d\nResultado: %.2f\n", getpid(), resultado);
    dormir_proceso("División");
}

void operacion_modulo(float *calificaciones, int total)
{
    if (total == 0)
        exit(EXIT_FAILURE);
    int resultado = (int)calificaciones[0];
    for (int i = 1; i < total; i++)
    {
        if ((int)calificaciones[i] == 0)
            exit(EXIT_FAILURE);
        resultado %= (int)calificaciones[i];
    }
    printf("\n[Módulo] PID: %d\nResultado: %d\n", getpid(), resultado);
    dormir_proceso("Módulo");
}


void mostrar_menu()// muestra el menú de operaciones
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