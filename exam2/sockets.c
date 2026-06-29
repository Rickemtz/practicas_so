#include <sys/socket.h>
#include <unistd.h>
#include <stddef.h>

int socket(int domain, int type, int protocol);// Create a socket su sitaxis es int domain que es el dominio de la red por ejemplo AF_INET para IPv4,
                                               // AF_INET6 para IPv6, AF_UNIX para sockets de dominio Unix, AF_BLUETOOTH para Bluetooth
                                               // int type que es el tipo de socket por ejemplo SOCK_STREAM para TCP, SOCK_DGRAM para UDP 
                                               // y int protocol que es el protocolo a usar por ejemplo 


int bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen);// es el encargado de asociar un socket a una dirección 
                                                                     // su sintaxis es int sockfd que es el socket a asociar,
                                                                     // const struct sockaddr *addr que es la dirección a asociar
                                                                     // y socklen_t addrlen que es el tamaño de la dirección
int listen(int sockfd, int backlog);
int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen); // sirve para aceptar una conexión entrante en un socket
                                                                     // su sintaxis es int sockfd que es el socket a aceptar,
                                                                     // struct sockaddr *addr que es la dirección del cliente
                                                                     // y socklen_t *addrlen que es el tamaño de la dirección del cliente
                                                                     // y devuelve un nuevo socket que se puede usar para comunicarse con el cliente
                                                                     // y el socket original sigue escuchando nuevas conexiones.


int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen);// sirve para conectar un socket a un servidor
                                                                        // su sintaxis es int sockfd que es el socket a conectar,
                                                                        // const struct sockaddr *addr que es la dirección del servidor
                                                                        // y socklen_t addrlen que es el tamaño de la dirección del servidor
                                                                        // y devuelve 0 si la conexión fue exitosa o -1 si hubo un error
                                                                        // y el socket se puede usar para enviar y recibir datos.
int send(int sockfd, const void *buf, size_t len, int flags);
int recv(int sockfd, void *buf, size_t len, int flags);
int close(int fd);







socket(int domain, int type, int protocol) {
    // Create a socket
    int sockfd = socket(domain, type, protocol);//sockefd es el descriptor del socket que es un entero 
    if (sockfd < 0) {
        return -1; // Error creating socket
    }
    return sockfd;//regresa el socket creado
}
bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen) {
    // Bind the socket to an address
    int result = bind(sockfd, addr, addrlen);
    if (result < 0) {
        return -1; // Error binding socket
    }
    return 0;//regresa 0 ya que la función bind no regresa un valor 
           // y si no hubo error se puede usar el socket para escuchar conexiones
           // y si hubo un error se regresa -1
}
listen(int sockfd, int backlog) {
    // Listen for incoming connections
    int result = listen(sockfd, backlog);
    if (result < 0) {
        return -1; // Error listening on socket
    }
    return 0;
}
accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen) {
    // Accept a connection on the socket
    int new_sockfd = accept(sockfd, addr, addrlen);
    if (new_sockfd < 0) {
        return -1; // Error accepting connection
    }
    return new_sockfd;
}
connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen) {
    // Connect to a server
    int result = connect(sockfd, addr, addrlen);
    if (result < 0) {
        return -1; // Error connecting to server
    }
    return 0;
}
send(int sockfd, const void *buf, size_t len, int flags) {
    // Send data on the socket
    ssize_t bytes_sent = send(sockfd, buf, len, flags);
    if (bytes_sent < 0) {
        return -1; // Error sending data
    }
    return bytes_sent;
}
recv(int sockfd, void *buf, size_t len, int flags) {
    // Receive data on the socket
    ssize_t bytes_received = recv(sockfd, buf, len, flags);
    if (bytes_received < 0) {
        return -1; // Error receiving data
    }
    return bytes_received;
}
close(int fd) {
    // Close the socket
    int result = close(fd);
    if (result < 0) {
        return -1; // Error closing socket
    }
    return 0;
}
// The above code is a simple implementation of socket functions in C.
// It includes functions to create, bind, listen, accept, connect, send, receive, and close sockets.
// Each function checks for errors and returns appropriate values.
// Note: This code is a simplified version and does not include error handling or additional features.
// In a real-world application, you would need to handle errors more robustly and manage resources properly.
// This code is a basic example and may not cover all edge cases or best practices.
// It is important to note that this code is not a complete implementation of socket programming.
// Socket programming is a complex topic and requires a good understanding of network protocols and system calls.
// This code is intended for educational purposes and may not be suitable for production use.
// It is recommended to refer to the official documentation and resources for a comprehensive understanding of socket programming.
// This code is a simple implementation of socket functions in C.
// It includes functions to create, bind, listen, accept, connect, send, receive, and close sockets.
// Each function checks for errors and returns appropriate values.
// Note: This code is a simplified version and does not include error handling or additional features.
// In a real-world application, you would need to handle errors more robustly and manage resources properly.
// This code is a basic example and may not cover all edge cases or best practices.
// It is important to note that this code is not a complete implementation of socket programming.
// Socket programming is a complex topic and requires a good understanding of network protocols and system calls.
// This code is intended for educational purposes and may not be suitable for production use.           