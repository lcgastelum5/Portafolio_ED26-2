#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <Nodo.h>
#include <heap.h>
#include "Archivo.h"


int *crearEntero(int);
int compararEntero(void*,void*);
int compararArchivo(void*,void*);
void imprimir(void*);
int option, corre_programa = 1;

int main(void)
{	
	Heap heap = {NULL,0,HEAPMIN,compararEntero};
	heap.comparar = compararArchivo;
	/*int array[11] =  { 3, 5, 8, 10, 17, 11, 13, 19, 22, 24, 29};
	for(int i=0;i<11;i++)
	{
		insertarHeap(&heap,&array[i]);
	}
	imprimirHeap(&heap,imprimir);
	heapify_up(&heap);
	imprimirHeap(&heap,imprimir);*/
	
	while(corre_programa)
	{
		printf("\n\nMENU PRACTICA 7:\n\n");
		printf("[0] CAMBIAR PRIORIDAD\n");
		printf("[1] MOSTRAR COLA DE IMPRESION\n");
		printf("[2] AGREGAR ARCHIVO\n");
		printf("[3] PROCESAR/IMPRIMIR ARCHIVO\n");
		printf("[4] ELIMINAR ARCHIVO\n");
		printf("[5] ELIMINAR TODOS LOS ARCHIVOS\n");
		printf("[6] TERMINAR PROGRAMA\n");
		scanf("%d", &option);
		printf("\n\n\n");
		clear_buffer();
		
		switch(option)
		{
			case 0:
				if(heap.type == 1) heap.type = -1;
				else heap.type = 1;
				if(heap.cant > 1) heapify_up(&heap);
			break;
			
			case 1:
				if(!heap.cant)
				{
					printf("La cola está vacia");
					break;
				}
				printf("\n\nVersión arreglo: ");
				imprimirHeap(&heap, imprimir);
				printf("\n\nVersión árbol: \n");
				imprimirHeapA(&heap, 0, 0, imprimir);
				
			break;
			
			case 2:
				Archivo *nuevo = crearArchivo();
				if(nuevo) insertarHeap(&heap, nuevo);
			break;
			
			case 3:
				Archivo *ext = (Archivo*) extraerHeap(&heap);
				if(!ext) printf("La cola está vacia");
				else 
				{
					imprimir(ext);
					printf("\nArchivo procesado y eliminado de la cola");
				}
				
				free(ext);
			break;
			
			case 4:
			if(!heap.cant)
				{
					printf("La cola está vacia");
					break;
				}
				
			printf("\nSelecciona el archivo a eliminar: \n");
			for (int i = 0; i < heap.cant; i++){
				Archivo *actual = (Archivo*) heap.datos[i];
				printf("[%d] %s, %d pags\n", i, actual->nombre, actual->numeropagina);
			}

			int indice;
			printf("\nIngresa el indice del archivo a eliminar: ");
			scanf("%d", &indice);
			clear_buffer();
			if(indice < 0 || indice >= heap.cant)
			{
				printf("El indice no es válido");
				break;
			}

			Archivo *eliminado = (Archivo*) eliminarHeapI(&heap, indice);

			printf("\nArchivo %s eliminado\n", eliminado->nombre);
			free(eliminado); 
			break;
			
			case 5:
				if (heap.cant == 0) 
				{
					printf("\nLa cola está vacia\n");
					break;
				}
				
				while (heap.cant > 1)
				{
					void *archivo = removerHeap(&heap);
					free(archivo); 
				}	
				free(heap.datos[0]);
				free(heap.datos);
        
				heap.datos = NULL;
				heap.cant = 0;
				printf("\nArchivos eliminados\n");
			break;
			
			case 6:
				corre_programa = 0;
				if (heap.cant > 0)
				{
					while (heap.cant > 1)
					{
						void *archivo = removerHeap(&heap);
						free(archivo);
					}
					free(heap.datos[0]);
					free(heap.datos);
				}
			break;
		}
		
	}
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}

int *crearEntero(int num)
{
	int *dato = calloc(1,sizeof(int));
	*dato = num;
	return dato;
}

void imprimir(void *dato)
{
	Archivo *arch = (Archivo*) dato;
	printf("[%s:  %d pags]", arch->nombre, arch->numeropagina);
}

int compararEntero(void *pa,void *pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if(a<b)return -1;
	if(a>b)return 1;
	else return 0;
}

int compararArchivo(void *pa, void *pb)
{
	Archivo *a = (Archivo*)pa;
	Archivo *b = (Archivo*)pb;

	if (a->numeropagina < b->numeropagina) return -1;
	if (a->numeropagina > b->numeropagina) return 1;
	return 0;
}