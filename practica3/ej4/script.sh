#!/bin/bash

echo "" > "$1.dat"

for ((size = $2; size <= $3; size+=$4)); do
    echo "Ejecutando para N = $size"
    ./"$1" $size >> "$1.dat"
done
