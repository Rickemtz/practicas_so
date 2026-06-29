#!/bin/bash

# Verifica si se proporcionó un nombre de proceso
if [ -z "$1" ]; then
    echo "Uso: $0 <nombre_proceso>"
    exit 1
fi

PROCESO=$1

# Verifica si el proceso está en ejecución
if pgrep -x "$PROCESO" > /dev/null; then
    : # No hacer nada si el proceso existe
else
    echo "El proceso '$PROCESO' no se está ejecutando."
    exit 1
fi


if [ -f "calificaciones.csv" ]; then
    : # No hacer nada si existe
else
    echo "El archivo de calificaciones no existe. Creando uno nuevo..."
    exit 1
fi

# Función para mostrar el monitoreo
monitorear_proceso() {
    clear
    echo "El archivo de calificaciones se encuentra en:"
    echo -e "\e[1;34m$(realpath calificaciones.csv)\e[0m"
    echo "------------------------------------------------------------"
    echo "Monitoreo de: $PROCESO"
    echo "------------------------------------------------------------"
    echo  "ID   Nombre  Estado  Usuario Argumentos"
    echo "------------------------------------------------------------"
    
    # Obtiene información del proceso
    ps -eo pid,comm,state,user,args | grep -w "$PROCESO" | grep -v "grep" | grep -v "./monitoreo.sh calc_fork"|  while read -r line; 
    do
        echo -e "$line"
    done

    echo "------------------------------------------------------------"
    echo "Árbol de procesos:"
    echo "------------------------------------------------------------"
    
    # Muestra el árbol de procesos
    pstree -p | grep --color=always "$PROCESO" | grep -v "grep" | grep -v "./monitoreo.sh calc_fork" | while read -r line;
    do
        echo -e "$line"
    done 
}

# Monitoreo en tiempo real
while true; do
    monitorear_proceso
    sleep 2
done