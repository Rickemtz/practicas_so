#!/bin/bash
# poda.sh – Realiza la poda en varias etapas de la “flor” de manera interactiva
#
# Uso: ./poda.sh flor
# Se asume que los procesos de la flor tienen el nombre "flor"

if [ -z "$1" ]; then # Comprobar si se pasó un argumento 
    echo "Uso: $0 <nombre_proceso>"
    exit 1
fi

proc="$1" # Nombre del proceso a podar 

mostrar_arbol() {
    echo "Árbol de procesos:"
    pstree -p | grep "$proc"
}

# Confirmar inicio de la poda
read -p "¿Iniciar poda? (s/n): " respuesta
if [[ ! "$respuesta" =~ ^[sS] ]]; then
    echo "Poda cancelada."
    exit 0
fi

# Identificar la raíz
root=$(pgrep -x "$proc" | sort -n | head -n 1)
if [ -z "$root" ]; then
    echo "No se encontraron procesos con el nombre '$proc'."
    exit 1
fi

# Identificar pétalos, centros y tallos
petalos=()
centros=()
tallos=()

for pid in $(pgrep -x "$proc"); do
    hijos=$(pgrep -P "$pid")
    num_hijos=$(echo "$hijos" | wc -l)
    if [ -z "$hijos" ]; then
        petalos+=("$pid")
    elif [ "$num_hijos" -eq 2 ]; then
        centros+=("$pid")
    else
        tallos+=("$pid")
    fi
done

# 1. Raíz
if ps -p "$root" >/dev/null; then
    echo -e "\n[=== PODANDO RAÍZ ===]"
    echo "-> Matando raíz (PID: $root)"
    kill -TERM "$root"
    sleep 2
    mostrar_arbol
fi

# 2. Pétalos
if [ ${#petalos[@]} -gt 0 ]; then
    echo -e "\n[=== PODANDO PÉTALOS ===]"
    for pid in "${petalos[@]}"; do
        echo "-> Matando pétalo (PID: $pid)"
        kill -TERM "$pid"
        sleep 2
        mostrar_arbol
    done
fi

# 3. Centros
if [ ${#centros[@]} -gt 0 ]; then
    echo -e "\n[=== PODANDO CENTROS ===]"
    for pid in "${centros[@]}"; do
        echo "-> Matando centro (PID: $pid)"
        kill -TERM "$pid"
        sleep 2
        mostrar_arbol
    done
fi

# 4. Tallos (de abajo hacia arriba)
if [ ${#tallos[@]} -gt 0 ]; then
    echo -e "\n[=== PODANDO TALLOS ===]"
    for ((i=${#tallos[@]}-1; i>=0; i--)); do
        pid=${tallos[i]}
        echo "-> Matando tallo (PID: $pid)"
        kill -TERM "$pid"
        sleep 2
        mostrar_arbol
    done
fi

echo -e "\n[FLOR COMPLETAMENTE PODADA]"
