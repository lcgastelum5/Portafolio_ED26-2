#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <iostring.h>
#include <HashQ.h>
#include "Libro.h"
#include <arbol.h>


int folding(void *);
int foldingCadena(char *cadena); 
int foldingISBN(void *data);
int foldingTitulo(void *data);
int foldingAutor(void *data);
int foldingInicialTitulo(void *data);
int foldingInicialAutor(void *data);
int foldingFecha(void *data);
int fn_buscarToArbol(HashQTable *hashtable, void *dato, Arbol *arbol);

int main(void)
{
	int option = 0, suboption = 0,corre_programa = 1;
	Libro libro;
	
	char isbnBuscado[30];
	char isbnEliminar[30];
	
	Acervo acervo = obtener_libros();
	
	HashQTable tablaISBN;
	tablaISBN.table = calloc(1000, sizeof(void*));
	tablaISBN.len = 1000;
	tablaISBN.cant = 0;
	tablaISBN.min = 30;
	tablaISBN.max = 60;
	tablaISBN.fixed = 60;
	tablaISBN.folding = foldingISBN;
	tablaISBN.imprimir = imprimirLibro;
	tablaISBN.comparar = compararISBN;
	tablaISBN.verbose = 0;

	HashQTable tablaTitulo;
	tablaTitulo.table = calloc(1000, sizeof(void*));
	tablaTitulo.len = 1000;
	tablaTitulo.cant = 0;
	tablaTitulo.min = 30;
	tablaTitulo.max = 60;
	tablaTitulo.fixed = 60;
	tablaTitulo.folding = foldingTitulo;
	tablaTitulo.imprimir = imprimirLibro;
	tablaTitulo.comparar = compararTitulo;
	tablaTitulo.verbose = 0;

	HashQTable tablaIniTitulo;
	tablaIniTitulo.table = calloc(1000, sizeof(void*));
	tablaIniTitulo.len = 1000;
	tablaIniTitulo.cant = 0;
	tablaIniTitulo.min = 30;
	tablaIniTitulo.max = 60;
	tablaIniTitulo.fixed = 60;
	tablaIniTitulo.folding = foldingInicialTitulo;
	tablaIniTitulo.imprimir = imprimirLibro;
	tablaIniTitulo.comparar = compararInicialTitulo;
	tablaIniTitulo.verbose = 0;

	HashQTable tablaAutor;
	tablaAutor.table = calloc(1000, sizeof(void*));
	tablaAutor.len = 1000;
	tablaAutor.cant = 0;
	tablaAutor.min = 30;
	tablaAutor.max = 60;
	tablaAutor.fixed = 60;
	tablaAutor.folding = foldingAutor;
	tablaAutor.imprimir = imprimirLibro;
	tablaAutor.comparar = compararAutor;
	tablaAutor.verbose = 0;

	HashQTable tablaIniAutor;
	tablaIniAutor.table = calloc(1000, sizeof(void*));
	tablaIniAutor.len = 1000;
	tablaIniAutor.cant = 0;
	tablaIniAutor.min = 30;
	tablaIniAutor.max = 60;
	tablaIniAutor.fixed = 60;
	tablaIniAutor.folding = foldingInicialAutor;
	tablaIniAutor.imprimir = imprimirLibro;
	tablaIniAutor.comparar = compararInicialAutor;
	tablaIniAutor.verbose = 0;

	HashQTable tablaFecha;
	tablaFecha.table = calloc(1000, sizeof(void*));
	tablaFecha.len = 1000;
	tablaFecha.cant = 0;
	tablaFecha.min = 30;
	tablaFecha.max = 60;
	tablaFecha.fixed = 60;
	tablaFecha.folding = foldingFecha;
	tablaFecha.imprimir = imprimirLibro;
	tablaFecha.comparar = compararFecha;
	tablaFecha.verbose = 0;	
	
	for(int i = 0; i < acervo.cantidad; i++)
	{
		fn_insertKey(&tablaISBN, acervo.libros + i);
		fn_insertKey(&tablaTitulo, acervo.libros + i);
		fn_insertKey(&tablaIniTitulo, acervo.libros + i);
		fn_insertKey(&tablaAutor, acervo.libros + i);
		fn_insertKey(&tablaIniAutor, acervo.libros + i);
		fn_insertKey(&tablaFecha, acervo.libros + i);
	}
	remap(&tablaISBN);
	remap(&tablaTitulo);
	remap(&tablaIniTitulo);
	remap(&tablaAutor);
	remap(&tablaIniAutor);
	remap(&tablaFecha);
		
	while(corre_programa)
	{
		printf("\n\nMENU PRACTICA 8:\n\n");
		printf("[0] Buscar Libro por ISBN\n");
		printf("[1] Buscar Libro por Título\n");
		printf("[2] Buscar Libro por Autor\n");
		printf("[3] Buscar Libro por Fecha\n");
		printf("[4] Eliminar libro por ISBN\n");
		printf("[5] Terminar Programa\n");
		scanf("%d", &option);
		printf("\n\n\n");
		clear_buffer();
		
		switch(option)
		{
			case 0:
				printf("\n\n\nBúsqueda por ISBN");
				printf("\nIngresa el ISBN a buscar ");
				scanf(" %29[^\n]", isbnBuscado);
				clear_buffer();

				libro = (Libro){"", "", "", 0, 0};
				strcpy(libro.isbn, isbnBuscado);

				Libro *encontrado = (Libro*) fn_searchKey(&tablaISBN, &libro);

				if (encontrado != NULL) 
				{
					printf("\nLibro encontrado\n");
					imprimirLibro(encontrado);
					printf("\n");
				}else printf("\nNo se encontro ningun libro con ese ISBN\n");
			break;
			
			case 1:
				printf("\n\n\nBúsqueda por Título");
				printf("\n1.En base a un título");
				printf("\n2.Rango de iniciales\n");
				scanf("%d", &suboption);
				clear_buffer();

				if (suboption == 1)
				{
					char tituloBuscado[100];
					printf("\nIngresa el título a buscar: ");
					scanf(" %99[^\n]", tituloBuscado);
					clear_buffer();

					libro = (Libro){"", "", "", 0, 0};
					strcpy(libro.titulo, tituloBuscado);

					Libro *encontrado = (Libro*) fn_searchKey(&tablaTitulo, &libro);

					if (encontrado != NULL)
					{
						printf("\nLibro encontrado\n");
						imprimirLibro(encontrado);
						printf("\n");
					}
					else printf("\nNo se encontro ningun libro con ese título\n");
				}
				else if (suboption == 2)
				{
					char iniInf, iniSup;
					printf("\nIngresa la inicial inferior: ");
					scanf(" %c", &iniInf);
					clear_buffer();
					printf("Ingresa la inicial superior: ");
					scanf(" %c", &iniSup);
					clear_buffer();

					iniInf = toupper(iniInf);
					iniSup = toupper(iniSup);

					Arbol arbol;
					arbol.raiz = NULL;
					arbol.comparar = compararTitulo;
					int total = 0;

					for (char c = iniInf; c <= iniSup; c++)
					{
						libro = (Libro){"", "", "", 0, 0};
						libro.titulo[0] = c;
						total += fn_buscarToArbol(&tablaIniTitulo, &libro, &arbol);
					}

					if (total > 0)
					{
						printf("\nLibros encontrados, ordenados por título:");
						imprimirOrden(arbol, imprimirLibro, ORDEN);
						printf("\n");
					}
					else printf("\nNo se encontraron libros en ese rango\n");

					liberarNodosArbol(arbol.raiz);
				}
			break;
			
			case 2:
				printf("\n\n\nBúsqueda por Autor");
				printf("\n1.En base a un autor");
				printf("\n2.Rango de iniciales\n");
				scanf("%d", &suboption);
				clear_buffer();

				if (suboption == 1)
				{
					char autorBuscado[100];
					printf("\nIngresa el nombre del autor: ");
					scanf(" %99[^\n]", autorBuscado);
					clear_buffer();

					libro = (Libro){"", "", "", 0, 0};
					strcpy(libro.autor, autorBuscado);

					Arbol arbol;
					arbol.raiz = NULL;
					arbol.comparar = compararFecha;
					int total = fn_buscarToArbol(&tablaAutor, &libro, &arbol);

					if (total > 0)
					{
						printf("\nLibros del autor, ordenados por fecha:");
						imprimirOrden(arbol, imprimirLibro, ORDEN);
						printf("\n");
					}
					else printf("\nNo se encontraron libros del autor\n");

					liberarNodosArbol(arbol.raiz);
				}
				else if (suboption == 2)
				{
					char iniInf, iniSup;
					printf("\nIngresa la inicial inferior del autor: ");
					scanf(" %c", &iniInf);
					clear_buffer();
					printf("Ingresa la inicial superior del autor: ");
					scanf(" %c", &iniSup);
					clear_buffer();

					iniInf = toupper(iniInf);
					iniSup = toupper(iniSup);

					Arbol arbol;
					arbol.raiz = NULL;
					arbol.comparar = compararInicialAutor;
					int total = 0;

					for (char c = iniInf; c <= iniSup; c++)
					{
						libro = (Libro){"", "", "", 0, 0};
						libro.autor[0] = c;
						total += fn_buscarToArbol(&tablaIniAutor, &libro, &arbol);
					}

					if (total > 0)
					{
						printf("\nLibros encontrados,cordenados por inicial del autor:");
						imprimirOrden(arbol, imprimirLibro, ORDEN);
						printf("\n");
					}
					else printf("\nNo se encontraron autores en ese rango\n");

					liberarNodosArbol(arbol.raiz);
				}
			break;
			
			case 3:
				printf("\n\n\nBúsqueda por Fecha de Publicación");
				printf("\n1. Año exacto");
				printf("\n2. Rango de años\n");
				scanf("%d", &suboption);
				clear_buffer();

				if (suboption == 1)
				{
					int anioBuscado;
					printf("\nIngresa el año a buscar: ");
					scanf("%d", &anioBuscado);
					clear_buffer();

					libro = (Libro){"", "", "", 0, 0};
					libro.fecha = anioBuscado;

					Arbol arbol;
					arbol.raiz = NULL;
					arbol.comparar = compararTitulo;
					int total = fn_buscarToArbol(&tablaFecha, &libro, &arbol);

					if (total > 0)
					{
						printf("\nLibros publicados en %d, ordenados por título:", anioBuscado);
						imprimirOrden(arbol, imprimirLibro, ORDEN);
						printf("\n");
					}
					else printf("\nNo se encontraron libros publicados en ese año\n");

					liberarNodosArbol(arbol.raiz);
				}
				else if (suboption == 2)
				{
					int anioInf, anioSup;
					printf("\nIngresa el año inicial: ");
					scanf("%d", &anioInf);
					clear_buffer();
					printf("Ingresa el año final: ");
					scanf("%d", &anioSup);
					clear_buffer();

					Arbol arbol;
					arbol.raiz = NULL;
					arbol.comparar = compararFechaTitulo;
					int total = 0;

					for (int anio = anioInf; anio <= anioSup; anio++)
					{
						libro = (Libro){"", "", "", 0, 0};
						libro.fecha = anio;
						total += fn_buscarToArbol(&tablaFecha, &libro, &arbol);
					}

					if (total > 0)
					{
						printf("\nLibros encontrados entre %d y %d, ordenados por fecha y título", anioInf, anioSup);
						imprimirOrden(arbol, imprimirLibro, ORDEN);
						printf("\n");
					}
					else printf("\nNo se encontraron libros en ese rango de años\n");

					liberarNodosArbol(arbol.raiz);
				}
			break;
			
			case 4:
				printf("\n\n\nEliminar Libro por ISBN");
				printf("\nIngresa el ISBN del libro a eliminar: ");
				scanf(" %29[^\n]", isbnEliminar);
				clear_buffer();

				libro = (Libro){"", "", "", 0, 0};
				strcpy(libro.isbn, isbnEliminar);

				Libro *objetivo = (Libro*) fn_searchKey(&tablaISBN, &libro);

				if (objetivo)
				{
					tablaTitulo.comparar = compararISBN;
					tablaIniTitulo.comparar = compararISBN;
					tablaAutor.comparar = compararISBN;
					tablaIniAutor.comparar = compararISBN;
					tablaFecha.comparar = compararISBN;
					
					fn_deleteKey(&tablaISBN, objetivo);
					fn_deleteKey(&tablaTitulo, objetivo);
					fn_deleteKey(&tablaIniTitulo, objetivo);
					fn_deleteKey(&tablaAutor, objetivo);
					fn_deleteKey(&tablaIniAutor, objetivo);
					fn_deleteKey(&tablaFecha, objetivo);

					tablaTitulo.comparar = compararTitulo;
					tablaIniTitulo.comparar = compararInicialTitulo;
					tablaAutor.comparar = compararAutor;
					tablaIniAutor.comparar = compararInicialAutor;
					tablaFecha.comparar = compararFecha;
					
					remap(&tablaISBN);
					remap(&tablaTitulo);
					remap(&tablaIniTitulo);
					remap(&tablaAutor);
					remap(&tablaIniAutor);
					remap(&tablaFecha);

					printf("\nLibro eliminado:\n");
					imprimirLibro(objetivo);
					printf("\n");
				}
				else printf("\nNo se encontro ningun libro con ese ISBN\n");
			break;
			
			case 5:
				corre_programa = 0;
			break;
		}

	}
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}


int folding(void *data)
{
	char *cadena = ((Libro*)data)->titulo;
	int key = 0,sector = 1,sumatoria=0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		//abc de
		sumatoria += cadena[i];
		if( i!=0 && (i+1)%3 == 0)
		{
			key+= sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}	
	key+= sector*sumatoria;
	return key;
}

int foldingCadena(char *cadena) 
{
	int key = 0,sector = 1,sumatoria=0;
	for (int i = 0; cadena[i]!='\0'; i++)
	{
		//abc de
		sumatoria += cadena[i];
		if ( i!=0 && (i+1)%3 == 0) 
		{
			key+= sector * sumatoria;
			sumatoria = 0;
			sector++;
		}
	}
	key += sector * sumatoria;
	return key;
}

int foldingISBN(void *data) 
{
	return foldingCadena(((Libro*)data)->isbn);
}

int foldingTitulo(void *data)
{
	return foldingCadena(((Libro*)data)->titulo);
}

int foldingAutor(void *data) 
{
	return foldingCadena(((Libro*)data)->autor);
}

int foldingInicialTitulo(void *data) 
{
	return toupper(((Libro*)data)->titulo[0]); 
}

int foldingInicialAutor(void *data) 
{
	return toupper(((Libro*)data)->autor[0]);
}

int foldingFecha(void *data) 
{
	return ((Libro*)data)->fecha; 
}

int fn_buscarToArbol(HashQTable *hashtable, void *dato, Arbol *arbol)
{
	int index, n_index, k = 0, key, encontrados = 0;
	key = hashtable->folding(dato);
	index = fn_hashQ(*hashtable, key);

	if (hashtable->table[index] == NULL)
		return 0;

	void *dataTable = hashtable->table[index];

	while (dataTable)
	{
		if (dataTable != hashtable && hashtable->comparar(dataTable, dato) == 0)
		{
			insertarArbolO(arbol, dataTable);
			encontrados++;
		}
		k++;
		n_index = fn_rehashQ(*hashtable, index, k);
		dataTable = hashtable->table[n_index];
	}

	return encontrados;
}