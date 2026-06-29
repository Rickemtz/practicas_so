#!/bin/bash

if [ $# -lt 1 ]; then
    echo "Uso: $0 <programa> [args...]"
    exit 1
fi

PROG="$1"
shift
LOG_INTERVAL=1

# Ejecutar el programa en background
echo "Lanzando $PROG $* ..."
./"$PROG" "$@" &
PID=$!
if ! kill -0 "$PID" 2>/dev/null; then
    echo "Error: El programa $PROG no pudo iniciarse correctamente o terminó prematuramente."
    exit 1
fi
echo "PID padre: $PID"
echo

# Función para obtener SHM IDs activos
function listar_shm {
    # Muestra shmid, key, bytes, nattch
    ipcs -m | awk 'NR>3 {print "shmid="$2, "key="$3, "size="$5, "nattch="$6}'
}

# Mientras el proceso siga vivo...
while kill -0 "$PID" 2>/dev/null; do
    echo "=== $(date '+%H:%M:%S') — PID $PID sigue corriendo ==="

    # 1) Árbol de procesos
    echo "--- Árbol de procesos ---"
    pstree -a -p "$PID" 2>/dev/null || echo "(no está pstree instalado)"

    # 2) Info detallada de los hijos directos
    echo "--- Hijos directos ---"
    CHILDREN=$(pgrep -P "$PID")
    if [ -n "$CHILDREN" ]; then
        echo "$CHILDREN" | while read CH; do
            ps -p "$CH" -o pid,stat,comm,args
        done
    else
        echo " (no tiene hijos)"
    fi

    # 3) Segmentos de memoria compartida
    echo "--- Memoria compartida (ipcs -m) ---"
    listar_shm
    echo

    sleep "$LOG_INTERVAL"
done

echo "PID $PID terminó. Saliendo de monitoreo."
