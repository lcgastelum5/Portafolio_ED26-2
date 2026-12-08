#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include "Cancion.h"


int main(void)
{
    int option,corre_programa, bucle, posicion, i;
  
	Canciones canciones = cargarCanciones();
	ListaD listaR = inicializarListaD();
	Nodod *actual = NULL, *aux = NULL;
	corre_programa=1;
	bucle = 0;
	Cancion *cancion;
    while(corre_programa)
    {
		if(!actual) printf("Ninguna<<--Ninguna-->>Ninguna");
		else{
			if(!actual->ant) printf("Ninguna");
			else printf(" %s ", (cancion = actual->ant->dato)->nombre);
			printf("<<--");
			printf(" %s ", (cancion = actual->dato)->nombre);
			printf("-->>");
			if(!actual->sig) printf("Ninguna");
			else printf(" %s ", (cancion = actual->sig->dato)->nombre);
		}
		
        printf("\n\r");
        printf("\n\r");
        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

        printf("\n\r Escoge opcion: ");
        scanf("%d",&option);
		clear_buffer();
		switch(option)
        {
        case 0:
				bucle = !bucle;

				if (bucle)
				{
					printf("\nModo bucle");
					listaR.inicio->ant = listaR.fin;
					listaR.fin->sig = listaR.inicio;
				}
				else
				{
					printf("\nFin del bucle");
					listaR.inicio->ant = NULL;
					listaR.fin->sig = NULL;
				}
				break;
				
        case 1:
				if (!listaR.inicio){
					printf("\nNo hay lista de reproducción");
					break;
				}

				if (actual->ant) actual = actual->ant;
				else if (bucle) actual = listaR.fin;
				else printf("\nNo existe canción anterior a la actual");
				break;
				
				printf("\nAhora reproduciendo %-20s ",((Cancion *)actual->dato)->nombre);
				break;
				
        case 2:
				if (!listaR.inicio){
					printf("\nNo hay lista de reproducción");
					break;
				}

				if (actual->sig) actual = actual->sig;
				else if (bucle) actual = listaR.inicio;
				else printf("\nNo existe canción siguiente a la actual");
				break;
				
				printf("\nAhora reproduciendo %-20s ",((Cancion *)actual->dato)->nombre);
				break;
				
		case 3:
				int opc;
				i=0;
				imprimirCanciones(canciones);

				printf("\n\nEscoge la canción que deseas agregar: ");
				scanf("%d", &opc);
				clear_buffer();

				if (opc < 1 || opc > canciones.cant){
					printf("\nCanción no válida.");
					break;
				}
				
				if (!listaR.inicio){
					insertarPosicionD(&listaR, &canciones.cancion[opc], 1);
					actual = listaR.inicio;
					printf("\nCanción agregada");
					break;
				}
				
				printf("\n¿En qué posición quieres colocarla? ");
				printf("\n\nLista de Reproducción:\n");
				
				aux = listaR.inicio;

				while (i < listaR.cant)
				{
					printf("\n%d. ", i);
					imprimirCancion(aux->dato);

					if (aux == actual) printf(" <-- Actual");

					aux = aux->sig;
					i++;
				}
				
				printf("\n\n");
				scanf("%d", &posicion);
				clear_buffer();

				if (posicion < 1 || posicion > listaR.cant + 1){
					printf("\nPosición no válida.");
					break;
				}

				insertarPosicionD(&listaR, &canciones.cancion[opc], posicion);

				if (listaR.cant == 1) actual = listaR.inicio;
	
				printf("\nCanción agregada");
				break;

        case 4:
		
				i=0;
				if (!listaR.inicio){
					printf("\nNo hay lista de reproducción.");
					break;
				}

				printf("\n\nLista de Reproducción:\n");
				
				aux = listaR.inicio;

				while (i<listaR.cant)
				{
					printf("\n%d. ", i);
					imprimirCancion(aux->dato);

					if (aux == actual) printf(" <-- Actual");

					aux = aux->sig;
					i++;
				}
                break;
				
        case 5:

				if (!listaR.inicio){
					printf("\nNo hay lista de reproducción.");
					break;
				}

				printf("\n\nLista de reproducción\n");
				aux = listaR.inicio;
				i=1;

				while (i < listaR.cant)
				{
					printf("\n%d. ", i);
					imprimirCancion(aux->dato);

					aux = aux->sig;
					i++;
				}

				printf("\n\nEscoge la canción que deseas eliminar: ");
				scanf("%d", &posicion);
				clear_buffer();

				if (posicion < 1 || posicion > listaR.cant){
					printf("\nPosición no válida.");
					break;
				}

				aux = listaR.inicio;

				for (i=1; i < posicion; i++)
				{
					aux = aux->sig;
				}

				if (aux == actual){
					if (aux->sig) actual = aux->sig;
					else actual = aux->ant;
				}

				if (aux->ant) aux->ant->sig = aux->sig;
				else listaR.inicio = aux->sig;

				if (aux->sig) aux->sig->ant = aux->ant;
				else listaR.fin = aux->ant;

				free(aux);
				listaR.cant--;

				if (listaR.cant == 0) actual = NULL;

				printf("\nCanción eliminada");
                break;
				
        case 6:
		
                if(!listaR.inicio){ 
					printf("No hay lista de reproducción");
					break;
				}
				
				actual = listaR.inicio;
				printf("\nAhora reproduciendo %-20s ",((Cancion *)actual->dato)->nombre);
                break;
				
        case 7:
		
                corre_programa=0;
                break;
        default:
                break;
        }
		printf("\n\nENTER PARA CONTINUAR...");
		clear_buffer();
    }
    printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}
