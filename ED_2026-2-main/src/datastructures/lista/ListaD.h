#ifndef LISTAD_H
#define LISTAD_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>

typedef struct
{
	Nodod *inicio;
	Nodod *fin;
	size_t cant;
	Orden orden;
	fn_comparar comparar;
}ListaD;

ListaD inicializarListaD(void);
void insertarFinalD(ListaD *lista,void *dato);
void insertarInicioD(ListaD *lista,void *dato);
void insertarPosicionD(ListaD *lista, void *dato, int posicion);
void insertarOrdenadoD(ListaD *lista,void *dato);
void imprimirListaFID(ListaD lista,fn_imprimir imprimir);
void imprimirListaIFD(ListaD lista,fn_imprimir imprimir);
void imprimirDatoD(void* dato,fn_imprimir imprimir);
void eliminarListaD(ListaD *lista,fn_free liberar);
void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar);
int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar);
void* obtenerDatoD(ListaD lista, void *dato, fn_comparar comparar);
void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden);

#endif