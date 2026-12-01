#!/bin/bash

programa="$1"
echo "" > "$programa.dat"


for ((i = 1; i <= 1000; i+= 20)); do
    echo "Ejecutando para N = $i"
    ./"$programa" "$i" >> "$programa.dat"
done

