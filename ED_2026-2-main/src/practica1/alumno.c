#include "alumno.h"


Alumno *crearAlumno(size_t matricula)
{
	Alumno *nuevo = calloc(1,sizeof(Alumno));
	nuevo->matricula = matricula;
	inputCadena("Captura nombre: ",nuevo->nombre,MAX);
	inputEntero("Captura semestre: ",&nuevo->semestre);
	inputFloat("Captura promedio: ",&nuevo->promedio);
	return nuevo;
}


void imprimirAlumno(void *a)
{	
	Alumno alumno = *(Alumno*)a;
	printf("%-8zu | ",alumno.matricula);
	printf("%-20s | ",alumno.nombre);
	printf("%3d | ",alumno.semestre);
	printf("%.2f | ",alumno.promedio);
}

int compararMatricula(void *a, void *b)
{
	Alumno *alumnoa = a;
	Alumno *alumnob = b;
	if(alumnoa->matricula > alumnob->matricula) return 1;
	else if(alumnoa->matricula < alumnob->matricula) return -1;
	else return 0;
}
int compararNombre(void *a, void *b)
{
	Alumno *alumnoa = a;
	Alumno *alumnob = b;
	if(strcmpIC(alumnoa->nombre, alumnob->nombre)) return 1;
	else if(strcmpIC(alumnoa->nombre, alumnob->nombre)) return -1;
	else return 0;	
}
int compararSemestre(void *a, void *b)
{
	Alumno *alumnoa = a;
	Alumno *alumnob = b;
	if(alumnoa->semestre > alumnob->semestre) return 1;
	else if(alumnoa->semestre < alumnob->semestre) return -1;
	else return 0;	
}
int compararPromedio(void *a, void *b)
{
	Alumno *alumnoa = a;
	Alumno *alumnob = b;
	if(alumnoa->promedio > alumnob->promedio) return 1;
	else if(alumnoa->promedio < alumnob->promedio) return -1;
	else return 0;		
}
