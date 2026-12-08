cflags = -std=c99 -O2 
dflags = -std=c99 -g
includes = -I ../iostring -I ../datastructures/nodo -I ../datastructures/lista -I ../datastructures/arbol -I ../datastructures/tablahash/cuadratica
libs = ../../lib -liostring -lHashQ -larbol
source = $(wildcard *.c) 
output = ../../bin/practica8

build :
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"
run :
	$(output).exe