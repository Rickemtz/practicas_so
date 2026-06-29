#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <archivo.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error al abrir el archivo");
        return EXIT_FAILURE;
    }

    int modulo = 0;
    char line[100];
    int first = 1;
    bool error = false;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        token = strtok(NULL, ",");
        if (token) {
            int value = atoi(token);
            if (first) {
                modulo = value;
                first = 0;
            } else {
                if (value == 0) {
                    fprintf(stderr, "Error: Módulo por cero\n");
                    error = true;
                    break;
                }
                modulo %= value;
            }
        }
    }
    fclose(file);

    if (error) return EXIT_FAILURE;

    printf("[Módulo] PID: %d\nResultado: %d\n", getpid(), modulo);
    printf("Durmiendo 15 segundos...\n");
    sleep(15);

    return EXIT_SUCCESS;
}
