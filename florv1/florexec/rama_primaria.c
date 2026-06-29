#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    printf("[Rama Primaria] PID: %d - Nivel: %s\n", getpid(), argc > 1 ? argv[1] : "desconocido");
    while (1)
    {
        sleep(1);
    }
    return 0;
}