#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

#include "interfaz.h"
#include "juego.h"
#include "ranking.h"

#define JUGAR 1
#define RANKING 2
#define REGLAS 3
#define SALIR 4

static bool convertirEntero(const char *texto, int *valor)
{
    int resultado = 0;

    if (texto[0] == '\0' || strlen(texto) > 6) {
        return false;
    }
    for (int i = 0; texto[i] != '\0'; i++) {
        if (!isdigit((unsigned char)texto[i])) {
            return false;
        }
        resultado = resultado * 10 + (texto[i] - '0');
    }
    *valor = resultado;
    return true;
}


static void recortarEspacios(char *texto)
{
    int inicio = 0;
    int fin = (int)strlen(texto);
    int k = 0;

    while (texto[inicio] != '\0' && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }
    while (fin > inicio && isspace((unsigned char)texto[fin - 1])) {
        fin--;
    }
    for (int i = inicio; i < fin; i++) {
        texto[k] = texto[i];
        k++;
    }
    texto[k] = '\0';
}

/* Descarta lo que quede de la línea en el buffer de entrada. */
void descartarResto(void)
{
    int caracter = getchar();
    while (caracter != '\n' && caracter != EOF) {
        caracter = getchar();
    }
}

void leerLinea(char *destino, int tamaniano) {
    if (fgets(destino, tamaniano, stdin) == NULL) {
        printf("\nSe cerró la entrada. Saliendo del programa...\n");
        exit(0);
    }
    int longitud = (int)strlen(destino);
    if (longitud > 0 && destino[longitud - 1] == '\n') {
        destino[longitud - 1] = '\0';
    } else {
        descartarResto();
    }
}

int pedirOpcion(char *mensaje, int minimo, int maximo) {
    char texto[LINEA];
    int valor = 0;
    bool valida = false;

    while (!valida) {
        printf("%s", mensaje);
        leerLinea(texto, LINEA);
        recortarEspacios(texto);
        if (convertirEntero(texto, &valor) && valor >= minimo && valor <= maximo) {
            valida = true;
        } else {
            printf("Opción inválida. Escribe un número del %d al %d.\n",
                   minimo, maximo);
        }
    }
    return valor;
}

int main() {
    int opcion, tablero, minas;
    char nombre[20];
    srand(time(NULL));
    do {
        mostrarmenu();
        opcion = pedirOpcion("Elige una opcion (1-4): ", JUGAR, SALIR);

        switch (opcion) {
            case JUGAR:
                pedirnombre(nombre);
                dificultad(&tablero, &minas);
                juego(nombre, tablero, minas);
                break;
            case RANKING:
                ranking();
                esperartecla();
                break;
            case REGLAS:
                system("clear");
                reglas();
                esperartecla();
                break;
            case SALIR:
                printf("\nSaliendo del programa...\n");
                break;
            default:
                printf("\nOpcion incorrecta.\n");
                esperartecla();
        }
    } while (opcion != SALIR);
    return 0;
}