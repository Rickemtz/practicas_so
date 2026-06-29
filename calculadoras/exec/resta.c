#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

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

    float resta = 0.0f;
    char line[100];
    int first = 1;
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        token = strtok(NULL, ",");
        if (token) {
            float value = atof(token);
            if (first) {
                resta = value;
                first = 0;
            } else {
                resta -= value;
            }
        }
    }
    fclose(file);

    printf("[Resta] PID: %d\nResultado: %.2f\n", getpid(), resta);
    printf("Durmiendo 15 segundos...\n");
    sleep(15);

    return EXIT_SUCCESS;
}
