#!/bin/bash



files=($(ls -1 ./plugins))

for f in "${files[@]}"
do
    file_name=$(echo $f | cut -d '.' -f1)
    gcc -fPIC -shared ./plugins/${f} -o ./plugins/${file_name}.so
done
