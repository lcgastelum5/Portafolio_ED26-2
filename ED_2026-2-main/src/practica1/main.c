#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Lista.h>
#include <ListaD.h>
#include "alumno.h"

void imprimir(void*);
int comparar(void*, void*);
int main(void)
/*
{	
	Lista lista  = inicializarLista();
	lista.comparar = compararMatricula;
	int opc = 0;
	size_t mat = 0;
	do
	{
		printf("\nMenu para opciones de lista\n");
		printf("\n1. Registrar Alumno");
		printf("\n2. Desplegar Alumnos");
		printf("\n3. Reordenar");
		printf("\n4. Buscar Alumno");
		printf("\n5. Borrar Alumno");
		printf("\n6. Finalizar Programa\n");
		scanf("%d", &opc);
		
		switch (opc)
		{
			case 1: printf("\nCaptura matricula: ");
					scanf("%zu",&mat);
					clear_buffer();
					Alumno *nuevo = crearAlumno(mat);
					insertarOrdenado(&lista, nuevo);
			break;
			case 2: imprimirLista(lista, imprimirAlumno);  
			break;
			case 3: int opcd = 0;
					int orden=0;
					printf("\nIntroduce el criterio a ordenar: ");
					printf("\n1. Matricula");
					printf("\n2. Nombre");
					printf("\n3. Semestre");
					printf("\n4. Promedio");
					printf("\n5. Salir\n");
					scanf("%d", &opcd);
					
					printf("\nIntroduce el orden: ");
					printf("\n1. Ascendente");
					printf("\n2. Descendente\n");
					scanf("%d", &orden);
					
					if(orden == 2){orden=-1;}
					
					switch(opcd)
					{
						case 1: ordenarLista(&lista,compararMatricula,orden);
						break;
						case 2: ordenarLista(&lista,compararNombre,orden);
						break;
						case 3: ordenarLista(&lista,compararSemestre,orden);	
						break;
						case 4: ordenarLista(&lista,compararPromedio,orden);
						break;
					}
					printf("\nLista Reordenada");
			break;
			case 4: char nom[MAX];
					int se = 0;
					float prom = 0;
					do
					{
						printf("\nIntroduce el criterio de busqueda: ");
						printf("\n1. Matricula");
						printf("\n2. Nombre");
						printf("\n3. Semestre");
						printf("\n4. Promedio");
						printf("\n5. Salir\n");
						scanf("%d", &opcd);
						
						switch(opcd)
						{
							case 1: printf("Introduce la matricula: ");
									scanf("%zu", &mat);
									if(buscarDato(lista, &mat, compararMatricula)) { imprimirDato(obtenerDato(lista, &mat, compararMatricula), imprimirAlumno);}
							break;
							case 2: printf("Introduce el nombre: ");
									scanf("%s", nom);
									if(buscarDato(lista, &nom, compararNombre)) { imprimirDato(obtenerDato(lista, &nom, compararNombre), imprimirAlumno);}
							break;
							case 3: printf("Introduce el semestre: ");
									scanf("%d", &se);
									if(buscarDato(lista, &se, compararSemestre)) { imprimirDato(obtenerDato(lista, &se, compararSemestre), imprimirAlumno);}
							break;
							case 4: printf("Introduce el promedio: ");
									scanf("%f", &prom);
									if(buscarDato(lista, &prom, compararPromedio)) { imprimirDato(obtenerDato(lista, &prom, compararPromedio), imprimirAlumno);}
							break;
						}
						
					}while(opcd!=5);
		
			break;
			case 5: printf("\nIntroduce la matricula del alumno a eliminar: ");
					scanf("%zu", &mat);
					eliminarDato(&lista, &mat, compararMatricula);
			break;
			case 6: 
			break;
		}
	}while (opc != 6);
	
	eliminarLista(&lista,free);
*/
{
	int arregloD[6] = {4,3,6,1,2,3};
	ListaD lista = inicializarListaD();
	lista.comparar = comparar;
	for(int i=0;i<6;i++)
	{
		insertarOrdenadoD(&lista, &arregloD[i]);
	}
	
	imprimirListaFID(lista, imprimir);
	printf("\n");
	imprimirListaIFD(lista, imprimir);


	printf("\n\nFin del programa");
	return 0;
}

void imprimir(void *dato)
{
	int a = *(int*)dato;
	printf("%d", a);
}


int comparar(void *pa, void *pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if(a>b) return 1;
	if(a<b) return -1;
	else return 0;
}
