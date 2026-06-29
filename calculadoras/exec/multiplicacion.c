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

    float producto = 1.0f;
    char line[100];
    
    // Error original: while (fgets(line, sizeof(line), file) {
    // Corrección: Cerrar correctamente el paréntesis de fgets
    while (fgets(line, sizeof(line), file)) {  // <-- Aquí estaba el error
        char *token = strtok(line, ",");
        token = strtok(NULL, ",");
        if (token) producto *= atof(token);
    }
    
    fclose(file);

    printf("[Multiplicación] PID: %d\nResultado: %.2f\n", getpid(), producto);
    printf("Durmiendo 15 segundos...\n");
    sleep(15);

    return EXIT_SUCCESS;
}
