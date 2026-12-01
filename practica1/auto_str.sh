#!/bin/bash


echo "" > "$1.dat"

for ((i = $2; i <= $3; i += $4));
do
	echo "Ejecutando para i=$i"
	"./$1" $i $5 $6 >> "$1.dat"
done
