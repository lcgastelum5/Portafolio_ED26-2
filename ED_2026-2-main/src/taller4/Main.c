#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>
#include <arbol.h>


int comparar(void*, void*);
int main(void)
{
	Arbol arbol;
	arbol.raiz = NULL;
	arbol.comparar = comparar;
	
	void imprimir(void*);
	
	int option, corre_programa;
	corre_programa = 1;
	int d1 = 6, d2 = 2, d3 = 1, d4 = 4, d5 = 3, d6 = 5, d7 = 8, d8 = 7, d9 = 9;
	int db = -1, da = 10;

	insertarArbolO(&arbol, &d1);
	insertarArbolO(&arbol, &d2);
	insertarArbolO(&arbol, &d3);
	insertarArbolO(&arbol, &d4);
	insertarArbolO(&arbol, &d5);
	insertarArbolO(&arbol, &d6);
	insertarArbolO(&arbol, &d7);
	insertarArbolO(&arbol, &d8);
	insertarArbolO(&arbol, &d9);
	
	while(corre_programa)
	{
		printf("\n\nTaller 4: \n\n");
		printf("1. Insertar Ordenado Arbol\n");
		printf("2. Flip Arbol\n");
		printf("3. Buscar Arbol\n");
		printf("4. Salir \n");
		printf("Escoge una opción: ");
		scanf("%d", &option);
		clear_buffer();
		
		switch(option)
		{
			case 1:
				imprimirArbol(arbol, imprimir);
				insertarArbolO(&arbol, &db);
				printf("\n\n\n");
				imprimirArbol(arbol, imprimir);
				
			break;
			
			case 2:
				imprimirArbol(arbol, imprimir);
				flipArbol(&arbol);
				printf("\n\n\n");
				imprimirArbol(arbol, imprimir);
			break;
			
			case 3:
				imprimirArbol(arbol, imprimir);
				void* dato;
				dato = buscarArbol(&arbol, &db);
				if(dato) printf("Dato encontrado: %d", *(int *)dato);
				else printf("No se encontró");
			break;
			
			case 4:
				corre_programa = 0;
			break;
		}
		
	}
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}

int comparar(void *pa, void *pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if(a>b) return 1;
	if(a<b) return -1;
	else return 0;
}

void imprimir(void *dato)
{
	printf("%d",*(int*)dato);
}