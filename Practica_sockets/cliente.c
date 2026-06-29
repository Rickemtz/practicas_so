#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 12345
#define BUFFER_SIZE 1024

typedef struct {
    int opcion;
    float operandos[2];
} Request;

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    Request req;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error al crear socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error al conectar");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Conectado al servidor en 127.0.0.1:%d\n", PORT);

    // Recibir menú
    if (recv(sock, buffer, BUFFER_SIZE, 0) <= 0) {
        perror("Error al recibir el menú");
        close(sock);
        exit(EXIT_FAILURE);
    }
    printf("Mensaje del servidor: %s", buffer);

    // Enviar opción
    printf("Opción: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    req.opcion = atoi(buffer);
    if (send(sock, &req.opcion, sizeof(int), 0) == -1) {
        perror("Error al enviar la opción");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Recibir solicitud de operandos
    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sock, buffer, BUFFER_SIZE, 0) <= 0) {
        perror("Error al recibir la solicitud de operandos");
        close(sock);
        exit(EXIT_FAILURE);
    }
    printf("Mensaje del servidor: %s", buffer);

    // Enviar operandos
    printf("Dame los operandos: ");
    scanf("%f %f", &req.operandos[0], &req.operandos[1]);
    if (send(sock, req.operandos, sizeof(float) * 2, 0) == -1) {
        perror("Error al enviar los operandos");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Recibir resultado
    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sock, buffer, BUFFER_SIZE, 0) <= 0) {
        perror("Error al recibir el resultado");
        close(sock);
        exit(EXIT_FAILURE);
    }
    printf("\nResultado:\n%s\n", buffer);

    close(sock);
    return 0;
}
