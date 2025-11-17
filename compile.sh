#!/bin/bash
nasm -f win64 src/asmdistance.asm -o out/asmdistance.obj
gcc -c src/main.c -o out/main.obj -m64
gcc -c src/cdistance.c -o out/cdistance.obj -m64
gcc -c src/utils.c -o out/utils.obj -m64
gcc out/main.obj out/asmdistance.obj out/cdistance.obj out/utils.obj -o out/main.exe -m64
