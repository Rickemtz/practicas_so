# Prácticas de Sistemas Operativos

Colección de prácticas en C (y Python) para la materia de **Sistemas Operativos**, cubriendo creación y monitoreo de procesos, comunicación entre procesos (IPC), sockets TCP y topología de redes.

**Autor:** Erick Ricardo Martínez Martínez  
**Materia:** Sistemas Operativos — UAM Iztapalapa

---

## Contenido

| # | Práctica | Tema principal | Directorio |
|---|----------|---------------|------------|
| 1 | Calculadora con `fork` / `vfork` | Creación de procesos | `calculadoras/fork_y_vfork/` |
| 2 | Calculadora con `exec` | Reemplazo de imagen de proceso | `calculadoras/exec/` |
| 3 | Árbol de procesos — La Flor (fork) | Jerarquía de procesos | `florv1/` |
| 4 | Árbol de procesos — La Flor (exec) | Procesos con ejecutables separados | `florv1/florexec/` |
| 5 | Memoria compartida | IPC con semáforos POSIX | `memj/memoria compartida/` |
| 6 | Sockets TCP | Comunicación cliente-servidor | `Practica_sockets/` |
| + | Topología Fat Tree | Redes — visualización | `fat_tree/` |

---

## Requisitos previos

- GCC con soporte C11 (`gcc --version`)
- `make` (opcional, compilación manual documentada abajo)
- `pstree`, `pgrep`, `ps` — para los scripts de monitoreo
- Python 3 + `networkx` + `matplotlib` — solo para la práctica de Fat Tree

---

## Formato del archivo de datos

La mayoría de las prácticas leen un CSV con el formato:

```
Nombre,Calificacion
Juan,8.3
Maria,9.5
Pedro,6.8
```

Se incluye un archivo `calificaciones.csv` de ejemplo en cada directorio.

---

## Práctica 1 — Calculadora con `fork` / `vfork`

Calculadora que opera sobre las calificaciones de un CSV. Disponible en dos versiones que contrastan el comportamiento de `fork()` vs `vfork()`.

**Versión fork**
```bash
cd calculadoras/fork_y_vfork/vf/fork
gcc -o calc_fork proc_calc.c
./calc_fork calificaciones.csv
```

**Versión vfork**
```bash
cd calculadoras/fork_y_vfork/vf/vfork
gcc -o vfork vforkcalc.c
./vfork calificaciones.csv
```

El proceso padre espera 15 segundos antes de hacer `wait()`, tiempo suficiente para observar la jerarquía con `pstree` o el script de monitoreo incluido.

> [!NOTE]
> `vfork` suspende al proceso padre hasta que el hijo llame a `_exit()` o `exec()`. Por eso se usa `_exit` en lugar de `exit` para no liberar recursos del padre.

---

## Práctica 2 — Calculadora con `exec`

Cada operación aritmética vive en un ejecutable independiente. El proceso principal hace `fork` + `execl` para lanzarlos.

```bash
cd calculadoras/exec
gcc -o suma      suma.c
gcc -o resta     resta.c
gcc -o multiplicacion multiplicacion.c
gcc -o division  division.c
gcc -o modulo    modulo.c
gcc -o mainexec  mainexec.c
./mainexec calificaciones.csv
```

Al elegir la opción **6 (todas)**, se crean 5 procesos hijos simultáneos, uno por operación.

**Monitoreo en tiempo real**
```bash
# En otra terminal, mientras mainexec está corriendo:
bash monitoreo.sh mainexec
```

---

## Práctica 3 — Árbol de procesos: La Flor (fork/vfork)

Crea una jerarquía de procesos con forma de flor:

```
RAIZ
└── Tallo-Raíz
    ├── Rama Secundaria (altura/2 niveles) → N pétalos
    └── Rama Primaria   (altura niveles)   → N pétalos
```

El tallo se construye con `fork()` encadenado; los pétalos se crean con `fork()` desde el centro de cada rama. Todos los procesos quedan en bucle infinito para poder ser inspeccionados.

```bash
cd florv1
gcc -o florv1 flor.c
./florv1 <altura> <num_petalos>
# Ejemplo:
./florv1 3 4
```

**Monitoreo**
```bash
bash monitoreo.sh florv1       # árbol de procesos en vivo
bash monitoreov2.sh florv1     # vista alternativa
bash poda.sh                   # terminar todos los procesos de la flor
```

---

## Práctica 4 — Árbol de procesos: La Flor con `exec`

Igual que la práctica 3, pero cada rol del proceso (tallo, rama primaria, rama secundaria, pétalo) es un ejecutable diferente lanzado con `execl()`.

```bash
cd florv1/florexec
gcc -o rama_primaria   rama_primaria.c
gcc -o rama_secundaria rama_secundaria.c
gcc -o petalo          petalo.c
gcc -o florexec        florexec.c -lm
./florexec <altura> <num_petalos>
```

```bash
bash monitoreoexec.sh florexec
```

> [!TIP]
> Usa `pstree -p $(pgrep -o florexec)` para ver el árbol completo con PIDs sin necesidad del script.

---

## Práctica 5 — Memoria compartida con semáforos

Implementación multi-proceso para calcular estadísticas de calificaciones usando **memoria compartida System V** y **semáforos POSIX** como mecanismo de sincronización.

Procesos independientes:

| Ejecutable | Función |
|------------|---------|
| `memcom`   | Proceso principal: carga el CSV en memoria compartida, lanza hijos y presenta el menú |
| `promedio` | Calcula el promedio de calificaciones |
| `maxima`   | Encuentra la calificación máxima |
| `minima`   | Encuentra la calificación mínima |
| `aprobados`| Cuenta alumnos con calificación ≥ 6 |
| `reprobados`| Cuenta alumnos con calificación < 6 |

```bash
cd "memj/memoria compartida"
gcc -o promedio   promedio.c   -lpthread
gcc -o maxima     maxima.c     -lpthread
gcc -o minima     minima.c     -lpthread
gcc -o aprobados  aprobados.c  -lpthread
gcc -o reprobados reprobados.c -lpthread
gcc -o memcom     memcom.c     -lpthread
./memcom datos.csv
```

> [!NOTE]
> Los semáforos de inicio (`semaforoComienzo[]`) sincronizan al proceso principal con los hijos: el menú señaliza al hijo correspondiente y espera su resultado antes de imprimir.

**Limpiar memoria compartida huérfana**
```bash
ipcs -m          # listar segmentos
ipcrm -m <shmid> # eliminar segmento específico
```

---

## Práctica 6 — Calculadora cliente-servidor con sockets TCP

Calculadora distribuida con arquitectura cliente-servidor sobre TCP en `127.0.0.1:12345`. El servidor hace `fork()` por cada conexión para atender múltiples clientes simultáneos.

**Operaciones soportadas:** Suma, Resta, Multiplicación, División, Módulo, Factorial, Todas.

```bash
cd Practica_sockets
gcc -o servidor servidor.c
gcc -o cliente  cliente.c
```

```bash
# Terminal 1
./servidor

# Terminal 2
./cliente
```

**Monitoreo**
```bash
bash monitoreo.sh servidor
```

> [!WARNING]
> El servidor maneja procesos zombie con `SIGCHLD` + `waitpid(WNOHANG)`. Si se termina abruptamente, verificar que no queden procesos huérfanos con `pgrep servidor`.

---

## Fat Tree — Topología de red (extra)

Visualiza una topología Fat Tree con `k` pods usando NetworkX y Matplotlib.

```bash
cd fat_tree
pip install networkx matplotlib
python fat_tree_topology.py
```

Modifica la variable `k` en el script para cambiar el tamaño de la red (por defecto `k=4`, que genera 4 pods, 4 switches core y 8 hosts por pod).

---

## Scripts de monitoreo

Cada práctica incluye un script `monitoreo.sh` con la misma interfaz:

```bash
bash monitoreo.sh <nombre_ejecutable>
```

El script usa `pgrep`, `ps` y `pstree` para mostrar en tiempo real la jerarquía de procesos, sus PIDs, estados y argumentos, refrescando cada segundo.
