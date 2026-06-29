#!/usr/bin/env bash

# Verifica si se proporcionó un nombre de proceso
if [ -z "$1" ]; then
    echo "Uso: $0 <nombre_proceso>"
    exit 1
fi

PROCESO=$1

# Verifica si el proceso está en ejecución
if ! pgrep -x "$PROCESO" > /dev/null; then
    echo "El proceso '$PROCESO' no se está ejecutando."
    exit 1
fi

# Función para mostrar el monitoreo
monitorear_proceso() {
    clear
    echo "------------------------------------------------------------"
    echo "Monitoreo de: $PROCESO"
    echo "------------------------------------------------------------"
    echo "Información del proceso:"
    echo "------------------------------------------------------------"
    echo "ID      Nombre      Estado      Usuario      Argumentos"
    echo "------------------------------------------------------------"

    ps -eo pid,comm,state,user,args | grep -w "$PROCESO" | grep -v "grep"

    echo "------------------------------------------------------------"
    echo "Árbol de procesos:"
    echo "------------------------------------------------------------"
    
    # Leer PIDs en un array, descartando líneas vacías
    mapfile -t PIDS < <(pgrep -x "$PROCESO" | sed '/^$/d') # esto lo hacemos para evitar el error de "Argument list too long" en caso de que haya muchos procesos

    if [ "${#PIDS[@]}" -gt 0 ]; then # verificamos si hay PIDs en el array si los hay entoncees de muestra e el árbol
        for pid in "${PIDS[@]}"; do
            echo "Árbol para PID $pid:"
            pstree -p -a "$pid" # la opción -p muestra el PID de cada proceso y -a muestra los argumentos de cada proceso
            echo "------------------------------------------------------------"
        done
    else
        echo "No se pudo encontrar el proceso '$PROCESO' para mostrar el árbol."
    fi


    echo "------------------------------------------------------------"
    echo "Conexiones activas:"
    echo "------------------------------------------------------------"

    lsof -i -n -P | grep -w "$PROCESO" # para mostrar las conexiones activas del proceso 
}

# Monitoreo en tiempo real
while true; do
    monitorear_proceso
    sleep 2
done
