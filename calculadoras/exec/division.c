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

    float division = 0.0f;
    char line[100];
    int first = 1;
    bool error = false;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        token = strtok(NULL, ",");
        if (token) {
            float value = atof(token);
            if (first) {
                division = value;
                first = 0;
            } else {
                if (value == 0) {
                    fprintf(stderr, "Error: División por cero\n");
                    error = true;
                    break;
                }
                division /= value;
            }
        }
    }
    fclose(file);

    if (error) return EXIT_FAILURE;

    printf("[División] PID: %d\nResultado: %.2f\n", getpid(), division);
    printf("Durmiendo 15 segundos...\n");
    sleep(15);

    return EXIT_SUCCESS;
}
