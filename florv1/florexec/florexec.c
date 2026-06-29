/*
 *  Recibe dos argumentos:
 *    argv[1]: Altura del tallo (número mayor a 0)
 *    argv[2]: Número de pétalos (número mayor a 0)
 *
 * La estructura que se crea es:
 *    - RAIZ: proceso original
 *    - Tallo-Raiz: primer hijo de la RAIZ
 *    - A partir de Tallo-Raiz se crean dos ramas:
 *         • Rama primaria: tallo lineal con longitud igual a la altura indicada,
 *           cuyo último proceso (centro primario) genera N pétalos usando exec()
 *         • Rama secundaria: tallo lineal con longitud igual a techo(altura/2),
 *           cuyo último proceso (centro secundario) genera N pétalos usando exec()
 *
 * Cada proceso ejecuta un programa externo para realizar su tarea.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <math.h> // Para ceil()

void crear_cadena(int longitud_tallo, int num_petalos, const char *programa_petalo, const char *programa_rama)
{
    int nivel = 0;
    pid_t pid;

    while (nivel < longitud_tallo) // Crear el tallo
    {
        pid = fork();
        if (pid < 0)
        {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid > 0) // Proceso padre
        {
            // El padre permanece en este nivel del tallo
            char nivel_str[10];
            sprintf(nivel_str, "%d", nivel);
            execl(programa_rama, programa_rama, nivel_str, NULL);
            perror("execl (rama)");
            exit(EXIT_FAILURE);
        }
        else // Proceso hijo
        {
            nivel++;
        }
    }

    // El centro del tallo (último nivel)
    if (nivel == longitud_tallo)
    {
        for (int i = 0; i < num_petalos; i++)
        {
            pid_t pid_petalo = fork();
            if (pid_petalo < 0)
            {
                perror("fork");
                exit(EXIT_FAILURE);
            }

            if (pid_petalo == 0) // Proceso pétalo
            {
                char petalo_id[10];
                sprintf(petalo_id, "%d", i);
                execl(programa_petalo, programa_petalo, petalo_id, NULL);
                perror("execl (petalo)");
                exit(EXIT_FAILURE);
            }
        }

        // Centro permanece en bucle infinito
        execl(programa_rama, programa_rama, "centro", NULL);
        perror("execl (centro)");
        exit(EXIT_FAILURE);
    }

    // Procesos del tallo permanecen activos
    execl(programa_rama, programa_rama, "tallo", NULL);
    perror("execl (tallo)");
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Uso: %s <altura_tallo> <num_petalos>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int altura = atoi(argv[1]);
    int num_petalos = atoi(argv[2]);

    if (altura <= 0 || num_petalos <= 0)
    {
        fprintf(stderr, "Error: ambos valores deben ser mayores a 0\n");
        exit(EXIT_FAILURE);
    }

    // Crear Tallo-Raiz
    pid_t pid_tallo_raiz = fork();
    if (pid_tallo_raiz < 0)
    {
        perror("fork (Tallo-Raiz)");
        exit(EXIT_FAILURE);
    }

    if (pid_tallo_raiz == 0) // Proceso Tallo-Raiz
    {
        // Calcular altura para rama secundaria
        int altura_secundaria = (int)ceil((double)altura / 2);

        // Crear Rama Secundaria
        pid_t pid_rama_sec = fork();
        if (pid_rama_sec < 0)
        {
            perror("fork (Rama Secundaria)");
            exit(EXIT_FAILURE);
        }

        if (pid_rama_sec == 0)
        {
            crear_cadena(altura_secundaria, num_petalos, "./petalo", "./rama_secundaria");
            exit(EXIT_SUCCESS);
        }

        // Crear Rama Primaria
        pid_t pid_rama_prim = fork();
        if (pid_rama_prim < 0)
        {
            perror("fork (Rama Primaria)");
            exit(EXIT_FAILURE);
        }

        if (pid_rama_prim == 0)
        {
            crear_cadena(altura, num_petalos, "./petalo", "./rama_primaria");
            exit(EXIT_SUCCESS);
        }

        // Tallo-Raiz en espera
        execl("./rama_primaria", "rama_primaria", "tallo_raiz", NULL);
        perror("execl (tallo_raiz)");
        exit(EXIT_FAILURE);
    }
    else // Proceso RAIZ
    {
        // Raiz principal en espera
        execl("./rama_primaria", "rama_primaria", "raiz", NULL);
        perror("execl (raiz)");
        exit(EXIT_FAILURE);
    }
}
