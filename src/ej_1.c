/*
 Ejercicio 1: A partir del código TAD cola del profesor, implemente una función en C, tal que sea capaz de:
 - Sumar 10 a los elementos que se encuentren en las posiciones primas de la cola.
 - Restar 10 a los elementos que se encuentren en las posiciones perfectas de la cola.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define CANT_NODOS_COLA 20

typedef struct cola {
    int clave;
    struct cola* sig;
} cola_t;

void crearCola(cola_t **);
bool esVacia(cola_t *);
void encolar(cola_t **, int);
void desencolar(cola_t **, int *);

void liberarCola(cola_t **);

bool esPrimo(int);
bool esPerfecto(int);
int incrementarPosicionesPrimas(cola_t *, int);
int incrementarPosicionesPerfectas(cola_t *, int);

int main() {
    cola_t *cola;
    int sumados, restados;

    crearCola(&cola);
    
    for (int i = 0; i < CANT_NODOS_COLA; i++) encolar(&cola, i);
    
    printf("\e[1;36m[incrementarPosicionesPrimas]: ejecutando...\e[0m\n");
    sumados = incrementarPosicionesPrimas(cola, 10); /* Sumar 10 a posiciones con valores primos */
    printf("\e[1;32m[Resultado]: se realizaron %d incrementos a elementos primos\e[0m\n\n", sumados);

    printf("\e[1;36m[incrementarPosicionesPerfectas]: ejecutando...\e[0m\n");
    restados = incrementarPosicionesPerfectas(cola, -10); /* Restar 10 a posiciones con valores perfectos */
    printf("\e[1;33m[Resultado]: se realizaron %d decrementos a elementos perfectos\e[0m\n\n", restados);
    
    liberarCola(&cola);
    printf("\e[1;35m[Cola %lx]: Cola liberada\e[0m\n", (void *)cola);
    return 0;
};

void crearCola(cola_t ** cola) {
    *cola = NULL;
}

bool esVacia(cola_t * cola) {
    return (cola == NULL);
}

void encolar(cola_t **cola, int clave) {
    cola_t * nodo = (cola_t *)malloc(sizeof(cola_t));
    if (nodo == NULL)
        return;
    
    nodo->clave = clave;
    nodo->sig = NULL;

    if (esVacia(*cola)) {
        *cola = nodo;
    } else {
        cola_t *aux = *cola;
        while (aux->sig != NULL) {
            aux = aux->sig;
        }
        aux->sig = nodo;
    }
}

void desencolar(cola_t **cola, int *elemento) {
    if (!esVacia(*cola)) {
        cola_t *aux = *cola;
        *cola = (*cola)->sig;
        *elemento = aux->clave;
        free(aux);
    }
}

void liberarCola(cola_t **cola) {
    while (!esVacia(*cola)) {
        cola_t *aux = *cola;
        *cola = (*cola)->sig;
        free(aux);
    }
    free(*cola);
}

bool esPrimo(int numero) {
    if (numero <= 1) return false;
    for (int i = 2; i <= numero / 2; i++) {
        if (numero % i == 0) return false;
    }
    return true;
}

bool esPerfecto(int numero) {
    if (numero <= 1) return false;
    int suma = 1;
    for (int i = 2; i <= numero / 2; i++) {
        if (numero % i == 0) {
            suma += i;
        }
    }
    return (suma == numero); /* verdadero si la suma de sus divisores es igual al número */
}

int incrementarPosicionesPrimas(cola_t *cola, int incremento) {
    if (cola == NULL) return -1;
    int pos = 1; /* posición del primer nodo(frente) en la cola*/
    int incrementos_realizados = 0; /* conteo de cuantos elementos se incrementaron */
    cola_t *i = cola;
    
    while (i != NULL) {
        if (esPrimo(pos)) {
            printf("\e[1;35m[Cola 0x%06X]: \e[1;36mPrimo %d\e[1;97m -> elem: \e[1;32m%d + %d = %d\e[0m\n", (void *)cola, pos, i->clave, incremento, i->clave + incremento);
            i->clave += incremento;
            incrementos_realizados++;
        };
        i = i->sig;
        pos++;
    }
    return incrementos_realizados;
}

int incrementarPosicionesPerfectas(cola_t *cola, int incremento) {
    if (cola == NULL) return -1;
    int pos = 1; /* posición del primer nodo(frente) en la cola*/
    int incrementos_realizados = 0; /* conteo de cuantos elementos se incrementaron */
    cola_t *i = cola;
    
    while (i != NULL) {
        if (esPerfecto(pos)) {
            printf("\e[1;35m[Cola 0x%06X] \e[1;33mPerfecto %d\e[1;97m -> elem: \e[1;32m%d + %d = %d\e[0m\n", (void *)cola, pos, i->clave, incremento, i->clave + incremento);
            i->clave += incremento;
            incrementos_realizados++;
        };
        i = i->sig;
        pos++;
    }
    return incrementos_realizados;
}