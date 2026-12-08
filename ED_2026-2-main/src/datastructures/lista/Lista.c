#include "Lista.h"

Lista inicializarLista(void)
{
	return (Lista){.inicio=NULL,.fin=NULL,.cant=0,.orden=NINGUNO};
}

void insertarOrdenado(Lista *lista, void *dato)
{
	Nodo *nodo = crearNodo(dato);
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = nodo;
		lista->cant++;
		return;
	}
	
	Nodo *aux, *auxd;
	aux = NULL;
	auxd = lista->inicio;
	
	if(lista->orden == ASCENDENTE)
	{
		while(auxd)
		{
			if(lista->comparar(dato, auxd->dato)<=0)
			{
				if(aux==NULL){lista->inicio = nodo;}
				else{aux->sig = nodo;}
				nodo->sig = auxd;
				lista->cant++;
				printf("Dato insertado correctamente");
				return;
			}
			aux = auxd;
			auxd = auxd->sig;
		}
	}else
	{
		while(auxd)
		{
			if(lista->comparar(dato, auxd->dato)>=0)
			{
				if(aux==NULL){lista->inicio = nodo;}
				else{aux->sig = nodo;}
				nodo->sig = auxd;
				lista->cant++;
				printf("Dato insertado correctamente");
				return;
			}
			aux = auxd;
			auxd = auxd->sig;
		}
	}
	aux->sig = nodo;
    lista->fin = nodo;
    nodo->sig = NULL;
	lista->cant++;
	printf("Dato insertado correctamente");
}

void imprimirLista(Lista lista,fn_imprimir imprimir)
{
	Nodo *aux;
	if(!lista.inicio)
	{
		printf("\n Lista vacia");
		return;
	}	
	printf("\n [CANT %zu]Lista: \n",lista.cant);
	aux = lista.inicio;
	while( aux )
	{
		imprimir(aux->dato);
		printf("\n");
		aux = aux->sig;
	}
}

void imprimirDato(void* dato, fn_imprimir imprimir)
{
		imprimir(dato);
		printf("\n");
}


void eliminarLista(Lista *lista,fn_free liberar)
{
	if( !lista->inicio) return;
	Nodo *aux;
	while( lista->inicio)
	{
		aux = lista->inicio;
		lista->inicio = lista->inicio->sig;
		if(liberar)
			liberar(aux->dato);
		free(aux);
	}
	lista->fin = lista->inicio;
	lista->cant = 0;
}

void insertarFinal(Lista *lista,void *dato)
{
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = crearNodo(dato);
		lista->cant++;
		return;
	}
	lista->fin->sig = crearNodo(dato);
	lista->fin = lista->fin->sig;
	lista->cant++;
}

void eliminarDato(Lista *lista,void *dato,fn_comparar comparar)
{	
	if(!lista->inicio)
	{
		printf("No existe la lista");
		return;
	}
	
	for(Nodo *ant=NULL,*elim=lista->inicio ; elim ; ant = elim , elim = elim->sig)
	{
		if( comparar( dato , elim->dato ) == 0)
		{
			if( lista->inicio == elim)
				lista->inicio = elim->sig;
			else
				ant->sig = elim->sig;
			if( lista->fin == elim)
				lista->fin = ant;
			free(elim);
			lista->cant--;
			printf("Dato eliminado");
			return;
		}
	}	
	printf("No se encontro el dato");
}

int buscarDato(Lista lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)
		return 0;
	while(lista.inicio)
	{
		if(comparar( dato, lista.inicio->dato ) == 0)
			return 1;
		lista.inicio = lista.inicio->sig;
	}
	
	return 0;
}

void* obtenerDato(Lista lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)
		return NULL;
	while(lista.inicio)
	{
		if(comparar( dato, lista.inicio->dato ) == 0)
			return lista.inicio->dato;
		lista.inicio = lista.inicio->sig;
	}
	
	return NULL;
}

void ordenarLista(Lista *lista,fn_comparar comparar,Orden orden)
{
	lista->comparar = comparar;
	lista->orden = orden;
	if(orden == NINGUNO)
		return;
	for( Nodo *i = lista->inicio ; i ; i = i->sig)
	{
		Nodo *cmp = i;
		for( Nodo *j = i->sig ; j ; j = j->sig)
		{
			if(orden == ASCENDENTE && comparar(cmp->dato,j->dato)>0)
				cmp = j;
			else if(orden == DESCENDENTE && comparar(cmp->dato,j->dato)<0)
				cmp = j;			
		}
		if(cmp!=i)
			swapNodo(i,cmp);
	}
}
