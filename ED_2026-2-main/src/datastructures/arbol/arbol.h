#ifndef ARBOL_H
#define ARBOL_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <Nodo.h>
#include <Pila.h>

#define PREORDEN 1
#define ORDEN 2
#define POSTORDEN 3
#define INVERSO 4
#define IZQUIERDA 0
#define DERECHA 1

typedef struct
{
	Nodoa *raiz;
	size_t cant;
	Orden orden;
	fn_comparar comparar;
}Arbol;

size_t altura(Arbol);
size_t alturaI(Arbol);
void insertarArbolO( Arbol *arbol, void *dato);
void flipArbol( Arbol *arbol);
void flipHijos(Nodoa* raiz);
void* buscarArbol( Arbol *arbol, void *dato);
void* buscarArbolO(Arbol *arbol, void *dato);
void imprimirArbol(Arbol arbol,fn_imprimir imprimir);
void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir);
void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion);
void preordenI(Arbol arbol,fn_imprimir imprimir);
void ordenI(Arbol arbol,fn_imprimir imprimir);
void postordenI(Arbol arbol,fn_imprimir imprimir);
void preorden(Nodoa *raiz,void (*imprimir)(void*));
void orden(Nodoa *raiz,void (*imprimir)(void*));
void inverso(Nodoa *raiz,void (*imprimir)(void*));
void postorden(Nodoa *raiz,void (*imprimir)(void*));
void eliminarArbol(Arbol *arbol, void *dato);
void equilibrarArbol(Arbol *arbol);
int contarNodos(Nodoa *raiz);
void guardarPreorden(Nodoa *raiz, Nodoa **nodos, int *indice);
Nodoa *reconstruirArbol(Nodoa **nodos, int inicio, int fin);
void eliminarPostorden(Nodoa *raiz);
void infixPostfix(char *infix, char *postfix);
int prioridad(char c);
int sOperador(char c);
Nodoa *postfixArbol(char *postfix);
double evaluarArbol(Nodoa *raiz, double valores[], int capturados[]);
void liberarNodosArbol(Nodoa *raiz);

#endif