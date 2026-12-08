#include "heap.h"

void insertarHeap(Heap *heap,void *dato)
{
	if( heap->cant!= 0)
	{
		//Agregar
		void **aux = NULL;
		while(!aux)
		{
			aux = realloc(heap->datos, (heap->cant+1)*sizeof(void*));
		}
		heap->datos = aux;
	}
	else
	{
		//Crear
		heap->datos = calloc(1,sizeof(void*));
	}
	heap->datos[ heap->cant++] = dato;
	//HEAPIFY
	heapify_up(heap);
}

void* removerHeap(Heap *heap)
{
	void *dato = NULL;
	if(heap->cant)
	{
		dato = heap->datos[0];
		heap->datos[0] = heap->datos[--heap->cant];		
		heap->datos = realloc(heap->datos, (heap->cant)*sizeof(void*));		
		heapify_down(heap);
	}	
	return dato;
}



void imprimirHeap(Heap *heap,fn_imprimir imprimir)
{
	printf("\n HEAP:");
	for(int i=0;i< heap->cant ; i++)
	{
		printf("\n ");
		imprimir(heap->datos[i]);
	}
}

void imprimirHeapA(Heap *heap, int indice, int nivel, fn_imprimir imprimir)
{
	int i;
	if (indice < heap->cant)
	{
		printf(" ");
		imprimir(heap->datos[indice]);

		int izq = 2 * indice + 1;
		int dch = 2 * indice + 2;

		if (dch < heap->cant)
		{
			printf("\n");
			for (i = 0; i < nivel + 1; i++)
			{
				if (i == nivel)
					printf(" |___________R ");
				else
					printf(" |             ");
			}
			imprimirHeapA(heap, dch, nivel + 1, imprimir);
		}

		if (izq < heap->cant)
		{
			printf("\n");
			for (i = 0; i < nivel + 1; i++)
			{
				printf(" |             ");
			}
			printf("\n");
			for (i = 0; i < nivel + 1; i++)
			{
				if (i == nivel)
					printf(" |___________L ");
				else
					printf(" |             ");
			}
			imprimirHeapA(heap, izq, nivel + 1, imprimir);
		}
	}
}

void *extraerHeap(Heap *heap){
	if (heap->cant == 0) return NULL;

	void *raiz = heap->datos[0];

	heap->cant--;
	if (heap->cant > 0){
		heap->datos[0] = heap->datos[heap->cant];
		heap->datos = realloc(heap->datos, (heap->cant)*sizeof(void*));

		heapify_down(heap);
	}else{
		free(heap->datos);
		heap->datos = NULL;
	}

	return raiz;
}

void* eliminarHeapI(Heap *heap, int indice) {

    if (!heap || indice < 0 || indice >= heap->cant) return NULL;

    void* eliminado = heap->datos[indice];

    heap->cant--;
    if (heap->cant > 0) {
        if (indice < heap->cant) {
            heap->datos[indice] = heap->datos[heap->cant];
        }

        void **aux = realloc(heap->datos, heap->cant * sizeof(void*));
        if (aux) heap->datos = aux;
        heapify_up(heap);
    } else {
        free(heap->datos);
        heap->datos = NULL;
    }

    return eliminado;
}

void intercambios(Heap *heap,Pila pila, int *arrNum)
{
	while(!pilaVacia(pila))
	{
		int padre = *(int*)pop(&pila);
		int cambio = padre;
		int izq = 2*padre+1;
		int dch = 2*padre+2;
		if( dch < heap->cant && heap->comparar(heap->datos[dch],heap->datos[cambio]) == heap->type )
			cambio = dch;
		if( heap->comparar(heap->datos[izq],heap->datos[cambio])  == heap->type)
			cambio = izq;
		if( cambio != padre)
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] =  heap->datos[cambio];
			heap->datos[cambio] =  aux;
			if( cambio < heap->cant/2 )
				push(&pila,&arrNum[cambio]);
		}
	}
}


void heapify_up(Heap *heap)
{
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
	{
		arrNum[i]=i;
		push(&pila,&arrNum[i]);
	}
	intercambios(heap,pila,arrNum);	
	free(arrNum);	
}


void heapify_down(Heap *heap)
{
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
		arrNum[i]=i;
	push(&pila,&arrNum[0]);
	intercambios(heap,pila,arrNum);	
	free(arrNum);	
}