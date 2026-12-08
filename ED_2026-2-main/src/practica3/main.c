#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>
#include <Cola.h>

void imprimir(void *);

int main(void)
{
	int option, corre_programa;
	corre_programa = 1;
	Pila pila = inicializarPila(-1);	
	Cola cola = inicializarCola();
    char cadena[30];
	void *datop;
	
	while(corre_programa)
	{
		printf("\n\nMenú de Opciones");
		printf("\n\n1.- Palíndromo");
		printf("\n2.- Verificación de paréntesis");
		printf("\n3.- Fin del programa");
		printf("\n4.- Taller 3");
	
		printf("\n\r Escoge opcion: ");
		scanf("%d",&option);
		clear_buffer();
		switch(option)
		{
			case 1:
				void *datoc;
				int p = 1;
				inputCadena("\n Captura cadena: ",cadena,30);
				
				if(cadena[0] == '\0') 
				{
					p = 0;
					break;
				}
	
				for(int i=0; cadena[i]!='\0' ; i++)
				{
					if(cadena[i] >= 65 && cadena[i] <= 90)
					{
						cadena[i]+=32;
					}
					
					if (cadena[i] != ' '){
						push(&pila, &cadena[i]);
						enqueue(&cola, &cadena[i]);
					}
				}			
				
				imprimirPila(pila,imprimir);
				
				while(pila.cima)
				{
						datoc = dequeue(&cola);
						datop = pop(&pila);
						if (*(char *)datoc != *(char *)datop)
						{
							p = 0;
							break;
						}									
				}
				
				if(p) printf("\n\nLa cadena si es un palindromo");
				else printf("\n\nLa cadena no es un palindromo");
				
				break;
				
			case 2:
				int v = 1;

				inputCadena("\n Captura cadena: ", cadena, 30);

				for(int i = 0; cadena[i] != '\0'; i++)
				{
					if(cadena[i] == '(' || cadena[i] == '[' || cadena[i] == '{')  push(&pila, &cadena[i]);
					else if(cadena[i] == ')' || cadena[i] == ']' || cadena[i] == '}')
					{
						if(!pila.cima)
						{
							v = 0;
							break;
						}

						datop = pop(&pila);

						if((*(char *)datop == '(' && cadena[i] != ')') || (*(char *)datop == '[' && cadena[i] != ']') ||
						(*(char *)datop == '{' && cadena[i] != '}'))
						{
							v = 0;
							break;
						}
					}
				}

				if(pila.cima)
				v = 0;

				if(v) printf("\n\nValido");
				else 
				{	
					printf("\n\nInvalido");
					break;
				}
				
				break;
				
			case 3:
				corre_programa = 0;
				break;
			
			case 4:
				inputCadena("\n Captura cadena: ",cadena,30);
	
				for(int i=0; cadena[i]!='\0' ; i++)
				{
						push(&pila, &cadena[i]);
				}															
				imprimirPila(pila, imprimir);
				ordenarPila(&pila);
				imprimirPila(pila, imprimir);
				
				break;
			
		}
		while (pila.cima)
		pop(&pila);

		while (cola.inicio)
		dequeue(&cola);
	}
	printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}


void imprimir(void *dato)
{
	printf("%c",*(char*)dato);
}