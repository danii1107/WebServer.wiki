#!/bin/bash

START_TIME=$(date +%s%N)

./procesos &

# Array para almacenar los PIDs de los clientes
declare -a CLIENT_PIDS

# Ejecutar el cliente 100 veces con mensajes diferentes
for i in {1..1000}; do
    ./client 
done

# Esperar un poco para que todos los clientes puedan conectarse
END_TIME=$(date +%s%N)
TIME_DIFF=$((END_TIME - START_TIME))

echo "El servidor de procesos está soportando $i conexiones simultáneas"
LC_NUMERIC=C printf "Tiempo total hasta recibir todas las respuestas: %.3f segundos\n" "$(bc <<< "scale=3; $TIME_DIFF/1000000000")"

