#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int *crearEntero(int);
void imprimir(void*);
int comparar(void*, void*);


int main(void)
{
	Nodoa *raiz = crearNodoa( crearEntero(4) );
	raiz->izq = crearNodoa(crearEntero(2) );
	raiz->izq->izq = crearNodoa(crearEntero(1) );
	raiz->izq->dch = crearNodoa(crearEntero(3) );
	raiz->dch =  crearNodoa(crearEntero(6) );	
	raiz->dch->izq =  crearNodoa(crearEntero(5) );
	raiz->dch->dch = crearNodoa(crearEntero(7) );
	Arbol arbol, arboli, arbold;
	arbol.comparar = comparar;
	arbol.raiz = raiz;
	printf("\n Altura %zu", altura(arbol));
	printf("\n Altura %zu", alturaI(arbol));
	printf("\n PREORDEN");
	imprimirOrden(arbol,imprimir,PREORDEN);
	printf("\n ORDEN");
	imprimirOrden(arbol,imprimir,ORDEN);
	printf("\n POSTORDEN");
	imprimirOrden(arbol,imprimir,POSTORDEN);
	
	
	printf("\n Arbol\n");
	imprimirArbol(arbol,imprimir);
	
	int option, corre_programa, ent;
	corre_programa = 1;
	void* dato, *bsq;
	
	while(corre_programa)
	{
		printf("\n\nPráctica 5: \n\n");
		printf("1. Insertar en Arbol\n");
		printf("2. Eliminar dato en Arbol\n");
		printf("3. Equilibrar el Arbol\n");
		printf("4. Mostrar árbol \n");
		printf("5. Terminar Programa \n");
		printf("Escoge una opción: ");
		scanf("%d", &option);
		clear_buffer();
		
		switch(option)
		{
			case 1:
				printf("\nIngresa el dato a insertar en el arbol: \n");
				scanf("%d", &ent);
				clear_buffer();

				insertarArbolO(&arbol, crearEntero(ent));
			break;
			
			case 2:
				printf("\nIngresa el dato a eliminar en el arbol: \n");
				scanf("%d", &ent);
				clear_buffer();
				
				bsq = crearEntero(ent);
				dato = buscarArbol(&arbol, bsq);
				
				if(!dato) printf("No se encontro el dato");
				else eliminarArbol(&arbol, dato);
				free(bsq);
			break;
			
			case 3:
				arboli.raiz = arbol.raiz->izq;
				arbold.raiz = arbol.raiz->dch;
				int ai = altura(arboli);
				int ad = altura(arbold);
				
				if( ai-ad > 1 || ai-ad < -1) 
				{
					equilibrarArbol(&arbol);
					printf("Arbol equilibrado");
				}
				else printf("\n\nEl arbol ya está equilibrado");
			break;
			
			case 4:
				imprimirArbol(arbol, imprimir);
			break;
			
			case 5:
				eliminarPostorden(arbol.raiz);
				corre_programa = 0;
				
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
	printf("%d",*(int*)dato); 
}

int comparar(void *pa, void *pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if(a>b) return 1;
	if(a<b) return -1;
	else return 0;
}