#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int *crearEntero(int);
void imprimir(void*);
int comparar(void*, void*);
int verificarExpresion(char *cadena);

int main(void)
{	
	int option, corre_programa;
	Arbol arbol;
	arbol.raiz = NULL;
	corre_programa = 1;
	char cadenai[30] = "";
	char cadenap[30] = "";
	
	while(corre_programa)
	{
		printf("\n\nEXPRESION: %s\n\n", cadenai);
		printf("[0] CAPTURAR EXPRESION\n");
		printf("[1] IMPRIMIR ARBOL DE EXPRESION\n");
		printf("[2] EVALUAR EXPRESION\n");
		printf("[3] TERMINAR PROGRAMA\n");
		scanf("%d", &option);
		printf("\n\n\n");
		clear_buffer();
		
		switch(option)
		{
			case 0:
				inputCadena("\n Captura cadena: ",cadenai,30);
				if(!verificarExpresion(cadenai)) 
				{	
					cadenai[0] = '\0';
					break;
				}
				else 
				{
					infixPostfix(cadenai, cadenap);
					arbol.raiz = postfixArbol(cadenap);
				}
			break;
			
			case 1:
				if(verificarExpresion(cadenai)) imprimirArbol(arbol, imprimir);
			break;
			
			case 2:
				if(!arbol.raiz) break;
				double valores[100] = {0}, resultado;	
				int capt[100] = {0};
				resultado = evaluarArbol(arbol.raiz, valores, capt);
				printf("\nResultado: %.2f\n", resultado);
			break;
			
			case 3:
				if(arbol.raiz)
				{
					eliminarPostorden(arbol.raiz);
					arbol.raiz=NULL;
				}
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
	printf("%c",*(char*)dato); 
}

int comparar(void *pa, void *pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if(a>b) return 1;
	if(a<b) return -1;
	else return 0;
}

int verificarExpresion(char *cadena)
{
	int v = 1;
	int nOperando = 1, sOperando = 0;
	void *datop;
	char *aux = cadena;
	Pila pila = inicializarPila(-1);

	for(int i = 0; cadena[i] != '\0'; i++)
	{
		if(cadena[i] == ' ') continue;

		if(cadena[i] == '(' || cadena[i] == '[' || cadena[i] == '{')
		{
			if(!nOperando)
			{
				v = 0;
				break;
			}

			push(&pila, &cadena[i]);
		}
		else if(cadena[i] == ')' || cadena[i] == ']' || cadena[i] == '}')
		{
			if(pilaVacia(pila) || nOperando)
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

			nOperando = 0;
		}
		else if(cadena[i] == '+' || cadena[i] == '-' ||
				cadena[i] == '*' || cadena[i] == '/' || cadena[i] == '^')
		{
			if(nOperando)
			{
				v = 0;
				break;
			}

			nOperando = 1;
		}
		else if((cadena[i] >= 'A' && cadena[i] <= 'Z') || (cadena[i] >= 'a' && cadena[i] <= 'z') || (cadena[i] >= '0' && cadena[i] <= '9'))
		{
			if(!nOperando)
			{
				v = 0;
				break;
			}

			nOperando = 0;
			sOperando = 1;
		}
		else
		{
			v = 0;
			break;
		}
	}

	if(!pilaVacia(pila) || nOperando || !sOperando)
		v = 0;

	if(v)
		printf("\n\nValido\n\n");
	else
	{
		printf("\n\nInvalido");
		cadena = aux;
	}

	return v;
}