#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <iostring.h>
#include "Laberinto.h"



Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino);
void imprimir(void *);

int main(void)
{
    Laberinto lab = crear_laberinto();
	//Movimientos mov;
	Coordenada origen = {1,1}; 
	Coordenada destino = {25,24};
	unsigned int nuevasCoor = 0;	
	inputEnteroSinSigno("\n Nuevas coordenadas? (1:SI 0:NO) : ",&nuevasCoor);
	if(nuevasCoor)
	{
		inputEntero("\n Captura Origen X: ",&origen.x);
		inputEntero(" Captura Origen Y: ",&origen.y);
		inputEntero("\n Captura Destino X: ",&destino.x);
		inputEntero(" Captura Destino Y: ",&destino.y);
	}
	setOrigen(lab,origen);
	setDestino(lab,destino);	
	
	Pila *pila = resolverLab(lab,origen,destino);
	
	
	
	
	imprimirLab(lab);
	liberarLaberinto(lab);
	imprimirPila(*pila, imprimir);
	eliminarPila(pila,free);
	free(pila);
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}


Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino)
{
		
	Pila *pila = crearPila();
	*pila = inicializarPila(-1);	
	Coordenada *punto, *nPunto = NULL;
	//PUSH INICIAL DEL ORIGEN
	punto = crearCoordenada(origen.x,origen.y);
	push(pila,punto);	
	//CICLO
	
	while( !pilaVacia(*pila))
	{
		printf("\n Presione enter para continuar....");
		clear_buffer();
		imprimirLab(lab);	
		
		punto = (Coordenada*)peek(*pila);
		
		if(lab[punto->x-1][punto->y] == 'B'){
			printf("Destino encontrado");
			nPunto = crearCoordenada(punto->x-1, punto->y);
			push(pila, nPunto);
			return pila;
		}
		
		else if(lab[punto->x+1][punto->y] == 'B'){
			printf("Destino encontrado");
			nPunto = crearCoordenada(punto->x+1, punto->y);
			push(pila, nPunto);
			return pila;
		}
			
		else if(lab[punto->x][punto->y-1] == 'B'){
			printf("Destino encontrado");
			nPunto = crearCoordenada(punto->x, punto->y-1);
			push(pila, nPunto);
			return pila;
		}
		
		else if(lab[punto->x][punto->y+1] == 'B'){
			printf("Destino encontrado");
			nPunto = crearCoordenada(punto->x, punto->y+1);
			push(pila, nPunto);
			return pila;
		}
		
		Movimientos mov = movimientosPosibles(lab,*punto);
		if(mov.right == 1){
            nPunto = crearCoordenada(punto->x, punto->y+1);
            push(pila, nPunto);
			lab[nPunto->x][nPunto->y] = '.';
		}
			
		else if(mov.left == 1){
            nPunto = crearCoordenada(punto->x, punto->y-1);
            lab[nPunto->x][nPunto->y] = '.';
            push(pila, nPunto);
		}

		else if(mov.down == 1){
            nPunto = crearCoordenada(punto->x+1, punto->y);
            lab[nPunto->x][nPunto->y] = '.';
            push(pila, nPunto);
		}
		
		else if(mov.up == 1){
            nPunto = crearCoordenada(punto->x-1, punto->y);
            lab[nPunto->x][nPunto->y] = '.';
            push(pila, nPunto);
		}
		
		else {
			lab[punto->x][punto->y] = 'o';
			pop(pila);
		}
		
	}
	return pila;
}

void imprimir(void *dato)
{
	printf("x:[%d], y:[%d]", ((Coordenada*)dato)->x, ((Coordenada*)dato)->y);
}

