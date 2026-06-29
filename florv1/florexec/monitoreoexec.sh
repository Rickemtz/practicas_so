#!/bin/bash
# monitoreoexec – Muestra el árbol de procesos y detalles de los procesos llamados con exec
#
# Uso: ./monitoreoexec <nombre_proceso>

if [ -z "$1" ]; then
    echo "Uso: $0 <nombre_proceso>"
    exit 1
fi

proc="$1"
echo "Programa a monitorear: $proc"

# Número de procesos encontrados
count=$(pgrep -x "$proc" | wc -l)
echo "Hay $count procesos llamados $proc"

if [ "$count" -eq 0 ]; then
    echo "No se encontraron procesos llamados '$proc'."
    exit 0
fi

# Se considera que la RAIZ es el proceso con el PID más pequeño
root=$(pgrep -x "$proc" | sort -n | head -n 1)
echo "El proceso padre es $root"

echo "EL ARBOL DE PROCESOS ES :"
pstree -p "$root"
echo "------------------------------------------"

echo "INFORMACION DE LOS PROCESOS LLAMADOS: '$proc'"
printf "    %-6s %-10s %-6s %-8s %-25s %-6s\n" "ID" "Nombre" "Estado" "Usuario" "Argumentos" "Padre"
ps -C "$proc" -o pid,comm,stat,user,args,ppid --no-headers

echo "------------------------------------------"
echo "NUMERO DE HIJOS Y FUNCION POR PROCESO"
# Se clasifica cada proceso de forma aproximada:
#   - RAIZ: PID igual al más pequeño
#   - Tallo-Raiz: se toma como el segundo PID más pequeño
#   - Petalo: procesos sin hijos
#   - Centro: procesos con 2 hijos (según lo generado en la práctica)
proc_list=($(pgrep -x "$proc" | sort -n))
tallo_raiz=${proc_list[1]}

for pid in "${proc_list[@]}"; do
    num_hijos=$(pgrep -P "$pid" | wc -l)
    role="Desconocido"
    if [ "$pid" -eq "$root" ]; then
        role="RAIZ"
    elif [ "$pid" -eq "$tallo_raiz" ]; then
        role="Tallo-Raiz"
    elif [ "$num_hijos" -eq 0 ]; then
        role="Petalo"
    elif [ "$num_hijos" -eq 1 ]; then
        role="Tallo"
    elif [ "$num_hijos" -eq 2 ]; then
        role="Centro"
    fi
    echo "Proceso:$pid - Num.Hijos:$num_hijos - Funcion:$role"
done

echo "------------------------------------------"
echo "Listado por grupos:"
echo "Petalos:"
for pid in "${proc_list[@]}"; do
    hijos=$(pgrep -P "$pid")
    if [ -z "$hijos" ]; then
        echo -n "$pid  "
    fi
done
echo ""
echo "Centros:"
for pid in "${proc_list[@]}"; do
    num_hijos=$(pgrep -P "$pid" | wc -l)
    if [ "$num_hijos" -eq 2 ]; then
        echo -n "$pid  "
    fi
done
echo ""
echo "Tallo:"
for pid in "${proc_list[@]}"; do
    if [ "$pid" -ne "$root" ] && [ "$pid" -ne "$tallo_raiz" ]; then
        num_hijos=$(pgrep -P "$pid" | wc -l)
        if [ "$num_hijos" -eq 1 ]; then
            echo -n "$pid  "
        fi
    fi
done
echo ""
echo "Tallo-Raiz:"
echo "$tallo_raiz"