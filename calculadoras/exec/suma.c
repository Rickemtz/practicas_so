#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <archivo.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");//Abrir el archivo CSV en modo lectura
    if (!file) {
        perror("Error al abrir el archivo");
        return EXIT_FAILURE;
    }

    float suma = 0.0f;
    char line[100];
    while (fgets(line, sizeof(line), file)) {//Leer cada línea del archivo CSV
        char *token = strtok(line, ",");//Separar la línea en tokens usando la coma como delimitador
        token = strtok(NULL, ",");
        if (token) suma += atof(token);//Convertir el token a flotante y sumarlo a la variable suma
    }
    fclose(file);

    printf("[Suma] PID: %d\nResultado: %.2f\n", getpid(), suma);
    printf("Durmiendo 15 segundos...\n");
    sleep(15);

    return EXIT_SUCCESS;
}
