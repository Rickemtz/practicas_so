#!/bin/bash
# monitoreo – Poda visual de la flor con árbol de procesos

# Función para mostrar el árbol de procesos
mostrar_arbol() {
    echo -e "\nÁrbol actual:"
    pstree -p "$root" || echo " [El proceso raíz ya no existe]"
    echo "----------------------------------"
}

if [ -z "$1" ]; then
    echo "Uso: $0 <nombre_proceso>"
    exit 1
fi

proc="$1"
echo "Monitoreando procesos: $proc"

# Obtener PIDs y raíz
proc_list=($(pgrep -x "$proc" | sort -n))
root=${proc_list[0]}
echo "Proceso raíz: $root"

# Clasificar procesos
petalos=()    # Hojas sin hijos
centros=()    # Padres directos de pétalos
tallos=()     # Procesos intermedios

for pid in "${proc_list[@]}"; do
    hijos=($(pgrep -P "$pid"))
    if [ ${#hijos[@]} -eq 0 ]; then
        petalos+=("$pid")
    else
        # Verificar si es centro (tiene algún hijo sin hijos)
        es_centro=0
        for hijo in "${hijos[@]}"; do
            if ! pgrep -P "$hijo" >/dev/null; then
                es_centro=1
                break
            fi
        done
        if [ "$es_centro" -eq 1 ]; then
            centros+=("$pid")
        elif [ "$pid" -ne "$root" ]; then
            tallos+=("$pid")
        fi
    fi
done

# Mostrar clasificación inicial
echo -e "\nProcesos clasificados:"
echo "Pétalos: ${petalos[*]}"
echo "Centros: ${centros[*]}"
echo "Tallos: ${tallos[*]}"
mostrar_arbol

# Poda interactiva
read -p "¿Iniciar poda? (s/n): " respuesta
if [[ ! "$respuesta" =~ ^[sS] ]]; then
    echo "Poda cancelada."
    exit 0
fi

# 1. Pétalos
if [ ${#petalos[@]} -gt 0 ]; then
    echo -e "\n[=== PODANDO PÉTALOS ===]"
    for pid in "${petalos[@]}"; do
        echo "-> Matando pétalo (PID: $pid)"
        kill -TERM "$pid"
        sleep 2
        mostrar_arbol
    done
fi

# 2. Centros
if [ ${#centros[@]} -gt 0 ]; then
    echo -e "\n[=== PODANDO CENTROS ===]"
    for pid in "${centros[@]}"; do
        echo "-> Matando centro (PID: $pid)"
        kill -TERM "$pid"
        sleep 2
        mostrar_arbol
    done
fi

# 3. Tallos (de abajo hacia arriba)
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

# Finalizar raíz si existe
if ps -p "$root" >/dev/null; then
    echo -e "\n[=== PODANDO RAÍZ ===]"
    echo "-> Matando raíz (PID: $root)"
    kill -TERM "$root"
    mostrar_arbol
fi

echo -e "\n[FLOR COMPLETAMENTE PODADA]"
