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
 *           cuyo último proceso (centro primario) genera N pétalos usando vfork()
 *         • Rama secundaria: tallo lineal con longitud igual a techo(altura/2),
 *           cuyo último proceso (centro secundario) genera N pétalos usando vfork()
 *
 * Cada proceso se mantiene en un bucle infinito para permitir
 * el monitoreo de la estructura de la flor :DDDDD
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>

void crear_cadena(int longitud_tallo, int num_petalos)
// longitud_tallo: Cantidad de procesos en el tallo (sin contar el centro)
// num_petalos: Cantidad de pétalos a crear desde el centro
// El último proceso en la cadena se considera el centro y crea los pétalos
{
    int nivel = 0;
    pid_t pid;

    while (nivel < longitud_tallo) // este while sirve para crear el tallo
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
            break;
        }
        else // Proceso hijo
        {
            nivel++;
        }
    }

    // El centro del tallo (último nivel)
    if (nivel == longitud_tallo)
    {
        // Crear pétalos con vfork y con vfork ya que el padre no espera a que el hijo termine

        for (int i = 0; i < num_petalos; i++)
        {
            pid_t pid_petalo = fork();
            if (pid_petalo < 0)
            {
                perror("vfork");
                exit(EXIT_FAILURE);
            }

            if (pid_petalo == 0) // Proceso pétalo
            {
                break;
            }
        }

        // Centro permanece en bucle infinito
        while (1)
        {
            sleep(1);
        }
        exit(EXIT_SUCCESS);
    }

    // Procesos del tallo permanecen activos
    while (1)
    {
        sleep(1);
    }
    exit(EXIT_SUCCESS);
}

// ##################################################################/
//  hasta aqui se crea el tallo y el centro del tallo
//  permanece en un bucle infinito para monitoreo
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

    /*
     * Estructura de la flor:
     * RAIZ (proceso original)
     * └── Tallo-Raiz (primer hijo)
     *     ├── Rama Secundaria (altura: techo(altura/2))
     *     └── Rama Primaria (altura: altura completa)
     */

    // aqui empieza la segunda parte del tallo
    //  RAIZ: proceso original

    // ##################################################################//

    // Crear Tallo-Raiz
    pid_t pid_tallo_raiz = fork(); // crea la raiz del tallo
    if (pid_tallo_raiz < 0)
    {
        perror("fork (Tallo-Raiz)");
        exit(EXIT_FAILURE);
    }

    if (pid_tallo_raiz == 0) // Proceso Tallo-Raiz
    {
        // Calcular altura para rama secundaria
        int altura_secundaria = (altura + 1) / 2;

        // Crear Rama Secundaria
        pid_t pid_rama_sec = fork();
        if (pid_rama_sec < 0)
        {
            perror("fork (Rama Secundaria)");
            exit(EXIT_FAILURE);
        }

        if (pid_rama_sec == 0)
        {
            crear_cadena(altura_secundaria, num_petalos);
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
            crear_cadena(altura, num_petalos);
            exit(EXIT_SUCCESS);
        }

        // Tallo-Raiz en espera
        while (1)
        {
            sleep(1);
        }
        exit(EXIT_SUCCESS);
    }
    else // Proceso RAIZ
    {
        // Raiz principal en espera
        while (1)
        {
            sleep(1);
        }
        exit(EXIT_SUCCESS);
    }
}
