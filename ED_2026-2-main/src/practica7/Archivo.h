#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <string.h>

typedef struct 
{
    char nombre[50];
    int numeropagina;
}Archivo;
 
void imprimirArchivo(void*);
void imprimirNombre(void*);
Archivo *crearArchivo();

#endif