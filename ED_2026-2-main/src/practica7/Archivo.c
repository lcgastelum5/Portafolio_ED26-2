#include "Archivo.h"

void imprimirArchivo(void *dato)
{
	Archivo *archivo = dato;
	printf("%-50s", archivo->nombre);
	printf("%d", archivo->numeropagina);
}

void imprimirNombre(void *dato)
{
	Archivo *archivo = dato;
	printf("%-50s", archivo->nombre);
}

Archivo* crearArchivo()
{
	Archivo *nuevo = (Archivo*) malloc(sizeof(Archivo));
	printf("Ingresa el nombre del nuevo archivo (MAX 50 caracteres): ");
	scanf(" %49[^\n]", nuevo->nombre);
	clear_buffer();
	printf("Ingresa la cantidad de páginas del archivo: ");
	scanf("%d", &nuevo->numeropagina);
	clear_buffer();
	
	return nuevo;
}