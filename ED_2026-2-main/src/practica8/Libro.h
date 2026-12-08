#ifndef LIBRO_H
#define LIBRO_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define CANT_LIBROS 50
#define MAX_ISBN 20
#define MAX_TITULO 45
#define MAX_AUTOR 30


typedef struct
{
    char isbn[MAX_ISBN];   //International Standard Book Number
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int fecha;
    int disponible;
}Libro;

typedef struct
{
	size_t cantidad;
	Libro *libros;	
}Acervo;


Acervo obtener_libros(void);
void imprimirLibro(void* vlibro);
int compararTitulo(void*,void*);
int compararISBN(void *a, void *b);
int compararAutor(void *a, void *b);
int compararInicialTitulo(void *a, void *b);
int compararInicialAutor(void *a, void *b);
int compararFecha(void *a, void *b);
int compararFechaTitulo(void *a, void *b);

#endif