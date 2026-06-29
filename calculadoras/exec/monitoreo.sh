#!/bin/bash
# monitoreo.sh - Monitor minimalista de jerarquía de procesos

# Verificar argumento
if [ $# -ne 1 ]; then
    echo "Uso: $0 <nombre_proceso>"
    exit 1
fi

PROCESO=$1
INTERVALO=1

# Verificar si el proceso está en ejecución
if ! pgrep -x "$PROCESO" > /dev/null; then
    echo "El proceso '$PROCESO' no se está ejecutando."
    exit 1
fi

# Verificar si el archivo de calificaciones existe 
if [ ! -f "calificaciones.csv" ]; then
    echo "El archivo de calificaciones no existe. Creando uno nuevo..."
    touch calificaciones.csv
fi

# Colores básicos
AMARILLO='\033[1;33m'
NC='\033[0m'

# Monitoreo 
while true; do
    clear  # Limpiar pantalla en cada iteración

    echo "El archivo de calificaciones se encuentra en:"
    echo -e "\e[1;34m$(realpath calificaciones.csv)\e[0m"
    
    echo "Monitoreo de: $PROCESO"
    echo "------------------------------------------------------------"
    echo  "ID   Nombre  Estado  Usuario Argumentos"
    echo "------------------------------------------------------------"
    
    # Obtiene información de todos los procesos relacionados
    pgrep -x "$PROCESO" | while read -r PID; do
        ps --ppid "$PID" -o pid,comm,state,user,args --no-headers
        ps -p "$PID" -o pid,comm,state,user,args --no-headers
    done

    # Título en color
    echo -e "=== JERARQUÍA DE PROCESOS (${AMARILLO}${PROCESO}${NC}) ==="
    
    # Obtener PID del proceso más antiguo (-o)
    PID=$(pgrep -o "$PROCESO")
    
    if [ -n "$PID" ]; then  # Si se encontró el PID
        # Mostrar árbol de procesos con:
        # -p: Mostrar PIDs
        pstree -p "$PID" | grep --color=auto -E "${PROCESO}|$"
        
        # Información adicional del proceso raíz
        echo -e "\nPID Principal: ${AMARILLO}${PID}${NC}"
        echo "Usuario: $(ps -o user= -p $PID)"
    else
        echo "Proceso no encontrado"  # Mensaje de error
    fi
    
    sleep $INTERVALO  # Esperar para refrescar
done
