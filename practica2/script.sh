
#!/bin/bash

echo "" > "$4.dat"

# Iterar sobre diferentes tamaños de entrada
for ((size = $1; size <= $2; size+=$3)); do
    echo "Ejecutando para N = $size"
    $4 $size $size >> "$4.dat"
done
