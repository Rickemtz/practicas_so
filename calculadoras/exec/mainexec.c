// Calculadora Exec 
// Autor: Erick Ricardo Martínez Martínez
// Materia: Sistemas Operativos
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void mostrar_menu() {//Función para mostrar el menú de operaciones
    printf("\n=== MENÚ DE OPERACIONES ===\n");
    printf("1. Suma\n2. Resta\n3. Multiplicación\n");
    printf("4. División\n5. Módulo\n6. Todas las operaciones\n");
    printf("Seleccione una opción: ");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {//Validación de argumentos de línea de comandos (se espera un archivo CSV)
        fprintf(stderr, "Uso: %s <archivo.csv>\n", argv[0]);
        exit(EXIT_FAILURE); 
    }

    mostrar_menu();
    int opcion;
    scanf("%d", &opcion);//Lectura de la opción seleccionada por el usuario

    const char *programs[] = {//Arreglo con los nombres de los ejecutables de las operaciones(suma, resta, multiplicación, división, módulo)
        "./suma", "./resta", "./multiplicacion",
        "./division", "./modulo"
    };
    int num_procs = 0;//Contador de procesos creados
    pid_t pids[5];//Arreglo para almacenar los PID de los procesos creados

    switch (opcion) {
        case 1 ... 5: {
            pid_t pid = fork();//Creación de un proceso hijo para ejecutar la operación 
            if (pid == 0) {//Código del proceso hijo
                execl(programs[opcion-1], programs[opcion-1], argv[1], NULL);// Ejecuta el programa correspondiente a la operación seleccionada
                perror("exec");// Error al ejecutar el programa
                exit(EXIT_FAILURE);//Termina el proceso hijo si falla la ejecución 
            } else if (pid < 0) {
                perror("fork");//error en la creación del proceso hijo
                exit(EXIT_FAILURE);
            }
            num_procs = 1;//indicador de que se creó un proceso
            break;
        }
        case 6: {//todas las operaciones
            for (int i = 0; i < 5; i++) {
                pid_t pid = fork();//creación de un proceso hijo para cada operación
                if (pid == 0) {
                    execl(programs[i], programs[i]+2, argv[1], NULL);
                    // Ejecuta cada uno de los programas de operaciones matemáticas en procesos hijos.
                    // programs[i] es el nombre del ejecutable (ej. "./suma").
                    // programs[i]+2 elimina los primeros dos caracteres ("./"), 
                    // dejando solo el nombre del programa (ej. "suma") para argv[0].
                    // argv[1] es el archivo CSV pasado como argumento al programa.

                    perror("exec");
                    exit(EXIT_FAILURE);
                } else if (pid < 0) {//error en la creación del proceso hijo
                    perror("fork");
                    exit(EXIT_FAILURE);
                }
                pids[i] = pid;//almacena el PID del proceso hijo
                num_procs++;//incrementa el contador de procesos creados
            }
            break;
        }
        default:
            printf("Opción inválida\n");
            exit(EXIT_FAILURE);
    }

    printf("[Padre] PID: %d\n", getpid());
    printf("Procesos creados: %d\n", num_procs);
    printf("Durmiendo 15 segundos para monitoreo...\n");
    sleep(15);//Espera 15 segundos para monitorear los procesos hijos

    for (int i = 0; i < num_procs; i++)//Espera a que todos los procesos hijos terminen de ejecutarse 
        wait(NULL);//Espera a que un proceso hijo termine

    return 0;
}
