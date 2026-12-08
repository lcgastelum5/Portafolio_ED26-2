#include "arbol.h"


size_t altura(Arbol arbol)
{
	Arbol arbol_izq,arbol_dch;
	if(!arbol.raiz) 
		return 0;
	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	size_t hi = altura(arbol_izq);
	size_t hd = altura(arbol_dch);
	if( hi>hd )
		return hi + 1;
	else
		return hd + 1;
}



size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;
	
	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			//SE RECORREN LOS HIJOS IZQUIERDOS
			// Apilar nodo padre antes del bajar
			push(&pila, actual);
			
			// Actualizar la altura máxima según la profundidad de la pila
			if (pila.cant > max_altura)
				max_altura = pila.cant;
			
			actual = actual->izq;
		}
		else
		{
			//Se consulta el padre
			Nodoa *padre = peek(pila);
			
			// Si existe hijo derecho y aún no lo hemos visitado, recorrer
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				// Remover si ya se recorrieron los hijos
				ultimo_visitado = pop(&pila);
			}
		}
	}

	return max_altura;	
}

void insertarArbolO(Arbol *arbol, void *dato)
{
	Nodoa *nuevo = crearNodoa(dato);
	Nodoa *actual = arbol->raiz;
	Nodoa *anterior = NULL;
	
	if(!arbol->raiz)
	{
		arbol->raiz = nuevo;
		return;
	}
	
	while (actual)
	{
		anterior = actual;
		
		if(arbol->comparar(dato, actual->dato) < 0)
			actual = actual->izq;
		else 
			actual = actual->dch;
	}
	
	if(arbol->comparar(dato, anterior->dato) < 0)
		anterior->izq = nuevo;
	else
		anterior->dch = nuevo;
}


void flipArbol(Arbol *arbol)
{
	if(!arbol->raiz) return;
	
	flipHijos(arbol->raiz);	
}

void flipHijos(Nodoa* raiz)
{
	if(!raiz) return;
	
	Nodoa* aux = raiz->izq;
	raiz->izq = raiz->dch;
	raiz->dch = aux;
	
	flipHijos(raiz->izq);
	flipHijos(raiz->dch);
}


void* buscarArbol(Arbol *arbol, void *dato)
{
	if(!arbol->raiz) return NULL;
	
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol->raiz;
	Nodoa *ultimo_visitado = NULL;
	
	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			if(arbol->comparar(actual->dato, dato) == 0) return actual->dato;
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				ultimo_visitado = pop(&pila);
			}
		}
	}
	
	return NULL;
}

void* buscarArbolO(Arbol *arbol, void *dato)
{
	if (!arbol->raiz) return NULL;

	Nodoa *actual = arbol->raiz;

    while (actual)
    {
        int cmp = arbol->comparar(actual->dato, dato);

        if (cmp == 0)
        {
            return actual->dato;
        }

        if (cmp == 1)
        {
            actual = actual->izq;
        }
        else
        {
            actual = actual->dch;
        }
    }

    return NULL;
}

void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir)
{
    int i;
    if (nodo != NULL)
        {
        printf(" ");
		imprimir(nodo->dato);
        if(nodo->dch)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->dch, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                printf(" |      ");
                //printf(" |      ");
            }
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}

void imprimirArbol(Arbol arbol,fn_imprimir imprimir)
{
	imprimir_arbol(arbol.raiz,0,imprimir);
}

void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			//preorden(arbol.raiz,imprimir);
			preordenI(arbol,imprimir);
			break;
		case ORDEN: 
			//orden(arbol.raiz,imprimir);
			ordenI(arbol,imprimir);
			break;
		case INVERSO: 
			inverso(arbol.raiz,imprimir);
			break;
		case POSTORDEN: 
			//postorden(arbol.raiz,imprimir);			
			postordenI(arbol,imprimir);
			break;
	}
}

void preordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir(actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}


void ordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);			
			printf(" \n");
			imprimir(padre->dato);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = padre;
		}
	}
}



void postordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
			{
				printf(" ");
				imprimir(padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}


void preorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	orden(raiz->dch,imprimir);	
}


void inverso(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);	
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);	
}

void eliminarArbol(Arbol *arbol, void *dato)
{
	if(!arbol->raiz) return;
	
	Nodoa **enl = &arbol->raiz;
	
	while (*enl != NULL)
	{
		int res = arbol->comparar(dato, (*enl)->dato);
		
		if(res == 0) break;
		else if(res == 1) enl = &(*enl)->dch;   
		else enl = &(*enl)->izq;
	}
	
	if(!*enl) return;
	
	Nodoa *actual = *enl;
	
	if(!actual->dch || !actual->izq)
	{
		if(actual->dch) *enl = actual->dch;
		else *enl = actual->izq;
		
		free(actual);
		return;
	}
	
	Nodoa **rmp = &actual->dch;
	
	while ((*rmp)->izq)
	{
		rmp = &(*rmp)->izq;
	}
	
	Nodoa *tmp = *rmp;
	
	actual->dato = tmp->dato;
	*rmp = tmp->dch;
	free(tmp);
}


void equilibrarArbol(Arbol *arbol)
{
    if (!arbol || !arbol->raiz)
        return;

    int tot = contarNodos(arbol->raiz);

    Nodoa **nodos = malloc(tot * sizeof(Nodoa *));

    if (nodos == NULL) return;

    int indice = 0;

    guardarPreorden(arbol->raiz, nodos, &indice);

    arbol->raiz = reconstruirArbol(nodos, 0, tot - 1);

    free(nodos);
}

int contarNodos(Nodoa *raiz)
{
    if (!raiz) return 0;

    return 1 + contarNodos(raiz->izq) + contarNodos(raiz->dch);
}

void guardarPreorden(Nodoa *raiz, Nodoa **nodos, int *indice)
{
    if (!raiz) return;

    guardarPreorden(raiz->izq, nodos, indice);

    nodos[*indice] = raiz;
    (*indice)++;

    guardarPreorden(raiz->dch, nodos, indice);
}

Nodoa *reconstruirArbol(Nodoa **nodos, int inicio, int fin)
{
    if (inicio > fin) return NULL;

    int medio = inicio + (fin - inicio) / 2;

    Nodoa *raiz = nodos[medio];

    raiz->izq = reconstruirArbol(nodos, inicio, medio - 1);
    raiz->dch = reconstruirArbol(nodos, medio + 1, fin);

    return raiz;
}

void eliminarPostorden(Nodoa *raiz)
{
    if (!raiz) return;

    eliminarPostorden(raiz->izq);
    eliminarPostorden(raiz->dch);

	free(raiz->dato);
    free(raiz);
}

void infixPostfix(char *infix, char *postfix)
{
	Pila pila = inicializarPila(-1);
	int j = 0;

	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];

		if(c == ' ') continue;

		if((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) postfix[j++] = c;
		
		else if(c == '(' || c == '[' || c == '{') push(&pila, &infix[i]);
		
		else if(c == ')' || c == ']' || c == '}')
		{
			while(*(char *)peek(pila) != '(' && *(char *)peek(pila) != '[' && *(char *)peek(pila) != '{')
			{
				char *op = pop(&pila);
				postfix[j++] = *op;
			}

			pop(&pila);
		}
		else if(sOperador(c))
		{
			while(!pilaVacia(pila) && sOperador(*(char *)peek(pila)) && prioridad(*(char *)peek(pila)) >= prioridad(c))
			{
				char *op = pop(&pila);
				postfix[j++] = *op;
			}

			push(&pila, &infix[i]);
		}
	}

	while(!pilaVacia(pila))
	{
		char *op = pop(&pila);
		postfix[j++] = *op;
	}

	postfix[j] = '\0';
}

int prioridad(char c)
{
	if(c == '+' || c == '-') return 1;

	if(c == '*' || c == '/') return 2;
	
	if(c == '^') return 3;

	return 0;
}

int sOperador(char c)
{
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

Nodoa *postfixArbol(char *postfix)
{
	Pila pila = inicializarPila(-1);

	for(int i = 0; postfix[i] != '\0'; i++)
	{
		char c = postfix[i];

		if(c == ' ') continue;

		if(!sOperador(c))
		{
			char *dato = malloc(sizeof(char));

			if(dato == NULL) return NULL;

			*dato = c;

			Nodoa *nuevo = malloc(sizeof(Nodoa));

			if(nuevo == NULL)
			{
				free(dato);
				return NULL;
			}

			nuevo->dato = dato;
			nuevo->izq = NULL;
			nuevo->dch = NULL;

			push(&pila, nuevo);
		}
		else
		{
			Nodoa *nuevo = malloc(sizeof(Nodoa));

			if(nuevo == NULL) return NULL;

			nuevo->dato = malloc(sizeof(char));

			if(nuevo->dato == NULL)
			{
				free(nuevo);
				return NULL;
			}

			*(char *)nuevo->dato = c;

			nuevo->dch = pop(&pila);
			nuevo->izq = pop(&pila);

			if(nuevo->izq == NULL || nuevo->dch == NULL)
			{
				free(nuevo->dato);
				free(nuevo);
				return NULL;
			}

			push(&pila, nuevo);
		}
	}

	if(pilaVacia(pila)) return NULL;

	Nodoa *raiz = pop(&pila);

	if(!pilaVacia(pila)) return NULL;

	return raiz;
}



double evaluarArbol(Nodoa *raiz, double valores[], int capturados[])
{
	if(raiz == NULL)
		return 0;

	char c = *(char *)raiz->dato;

	if(c >= '0' && c <= '9')
		return c - '0';

	if(!sOperador(c))
	{
		unsigned char indice = (unsigned char)c;

		if(!capturados[indice])
		{
			printf("Ingresa el valor de %c: ", c);
			scanf("%lf", &valores[indice]);

			capturados[indice] = 1;
		}

		return valores[indice];
	}

	double izq = evaluarArbol(raiz->izq, valores, capturados);
	double dch = evaluarArbol(raiz->dch, valores, capturados);

	switch(c)
	{
		case '+': return izq + dch;
		case '-': return izq - dch;
		case '*': return izq * dch;
		case '/':
			if(dch == 0)
			{
				printf("Error: division entre cero.\n");
				return 0;
			}
			return izq / dch;
		case '^': return pow(izq, dch);
	}

	return 0;
}

void liberarNodosArbol(Nodoa *raiz)
{
	if (!raiz) return;
	liberarNodosArbol(raiz->izq);
	liberarNodosArbol(raiz->dch);
	free(raiz);
}