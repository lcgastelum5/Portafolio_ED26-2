#include "Cancion.h"





Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		(Cancion){"Despacito","Luis Fonsi",2017},
		(Cancion){"Gangnam Style","PSY",2012},
		(Cancion){"Time of our lives","Pitbull",2014},
		(Cancion){"Fein","Travis Scott",2023},
		(Cancion){"Her","JVKE",2025},
		(Cancion){"Sparks","Coldplay",2000},
		(Cancion){"The night we met","Lord Huron",2015},
		(Cancion){"Creep","Radiohead",1992},
		(Cancion){"Love Today","Mika",2007},
		(Cancion){"Mutt","Leon Thomas",2024},
		(Cancion){"Congratulations","Mac Miller",2016},
		(Cancion){"Elephant","Tame Impala",2012},
		(Cancion){"No me destruyas","Zoé",2006},
		(Cancion){"Wonderwall","Oasis",1995},
		(Cancion){"September","Earth, Wind and Fire",1978}
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	printf("\n Canciones TOTAL:%zu",canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}
void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}