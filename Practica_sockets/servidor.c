#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <signal.h>

#define PORT 12345       // Puerto de escucha del servidor
#define BUFFER_SIZE 1024 // Tamaño del buffer de mensajes

typedef struct
{ // Estructura para almacenar la solicitud del cliente
    int opcion;
    float operandos[2]; // Dos operandos para las operaciones
} Request;

void manejar_zombies(int sig)
{ // Función para manejar procesos zombies
    while (waitpid(-1, NULL, WNOHANG) > 0)
        ; // Esperar a que todos los procesos hijos terminen
}

void calcular_operacion(int operacion, float op1, float op2, char *resultado)
{ // Función para calcular el resultado de una operación
    switch (operacion)
    {
    case 1:                                                  // Suma
        snprintf(resultado, BUFFER_SIZE, "%.2f", op1 + op2); // Formatear el resultado a dos decimales
        break;

    case 2: // Resta
        snprintf(resultado, BUFFER_SIZE, "%.2f", op1 - op2);
        break;

    case 3: // Multiplicación
        snprintf(resultado, BUFFER_SIZE, "%.2f", op1 * op2);
        break;

    case 4: // División
        if (op2 == 0)
            strcpy(resultado, "Error: División por cero");
        else
            snprintf(resultado, BUFFER_SIZE, "%.2f", op1 / op2);
        break;

    case 5: // Módulo
        snprintf(resultado, BUFFER_SIZE, "%d", (int)op1 % (int)op2);
        break;

    case 6:
    { // Factorial
        int n = (int)op1;
        if (n < 0)
        {
            strcpy(resultado, "Error: Número negativo");
            break;
        }
        int fact = 1;
        for (int i = 1; i <= n; i++)
            fact *= i;
        snprintf(resultado, BUFFER_SIZE, "%d", fact);
        break;
    }
    default:
        strcpy(resultado, "Operación no válida");
        break;
    }
}

void manejar_cliente(int client_fd)
{                             // Función para manejar la conexión con un cliente
    char buffer[BUFFER_SIZE]; // Buffer para recibir mensajes en el socket por el cliente
    Request req;              // Estructura para almacenar la solicitud del cliente

    // Enviar menú al cliente
    char menu[] = "Hola cliente! Bienvenido al servidor.\n"
                "Elige alguna de las operaciones:\n"
                "1) Suma\n"
                "2) Resta\n"
                "3) Multiplicación\n"
                "4) División\n"
                "5) Módulo\n"
                "6) Factorial\n"
                "7) Todas\n";
    send(client_fd, menu, strlen(menu), 0);

    // Recibir opción
    if (recv(client_fd, &req.opcion, sizeof(int), 0) <= 0)
    {                     // Recibir la opción del cliente
        close(client_fd); // Cerrar el socket del cliente
        return;           // Salir de la función
    }

    // Log en servidor
    printf("El usuario eligió la operación %d\n", req.opcion);

    // Solicitar operandos
    char solicitud_operandos[] = "Dame los operandos: ";                  // Solicitar los operandos al cliente desde el servidor
    send(client_fd, solicitud_operandos, strlen(solicitud_operandos), 0); // Enviar la solicitud al cliente desde el servidor

    // Recibir operandos
    if (recv(client_fd, req.operandos, sizeof(float) * 2, 0) <= 0)
    { // Recibir los operandos del cliente
        close(client_fd);
        return;
    }

    // Log en servidor
    printf("Bytes recibidos=%zu, números: %.2f y %.2f\n\n",
        sizeof(req), req.operandos[0], req.operandos[1]);

    char resultado[BUFFER_SIZE] = {0}; // Buffer para almacenar el resultado de la operación

    if (req.opcion == 7)
    {                                    // si el usuario elige la opción 7  (Todas las operaciones)
        char resultados[6][BUFFER_SIZE]; // Buffer para almacenar los resultados de las operaciones

        for (int i = 1; i <= 6; i++)
        { // Iterar sobre las operaciones
            calcular_operacion(i, req.operandos[0], req.operandos[1], resultados[i - 1]);
        }

        snprintf(resultado, BUFFER_SIZE,
                "Suma: %s\nResta: %s\nMultiplicación: %s\nDivisión: %s\nMódulo: %s\nFactorial: %s",
                resultados[0], resultados[1], resultados[2],
                resultados[3], resultados[4], resultados[5]);

        send(client_fd, resultado, strlen(resultado), 0);
    }
    else
    { // Operación individual
        calcular_operacion(req.opcion, req.operandos[0], req.operandos[1], resultado);
        send(client_fd, resultado, strlen(resultado), 0);
    }

    close(client_fd);
}

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    signal(SIGCHLD, manejar_zombies);

    // Crear socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("Error al crear socket");
        exit(EXIT_FAILURE);
    }

    // Configurar dirección
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Error en bind");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 5) == -1)
    {
        perror("Error en listen");
        exit(EXIT_FAILURE);
    }

    printf("Servidor escuchando en 127.0.0.1:%d...\n", PORT);

    while (1)
    {
        // Aceptar conexión
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) == -1)
        {
            perror("Error en accept");
            continue;
        }

        printf("Conexión recibida desde %s:%d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Crear proceso hijo para manejar la conexión
        if (fork() == 0)
        {
            close(server_fd);
            manejar_cliente(client_fd);
            exit(EXIT_SUCCESS);
        }
        close(client_fd);
    }

    close(server_fd);
    return 0;
}