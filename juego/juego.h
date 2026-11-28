#ifndef JUEGO_H
#define JUEGO_H

#include "interfaz.h"
#include "ranking.h"

#define MINAS_NORMAL 10
#define MINAS_DIFICIL 30
#define MAX_NOMBRE 20
#define MAX 15

void inicializar(int tablero_oculto[MAX][MAX], int tablero_jugador[MAX][MAX], int tamanio, int minas) {
    int fila, columna, fila_r, columna_r, minas_puestas = 0;
    for (fila = 0; fila < tamanio; fila++)
        for (columna = 0; columna < tamanio; columna++) {
            tablero_oculto[fila][columna] = 0;
            tablero_jugador[fila][columna] = 0;
        }
    while (minas_puestas < minas) {
        fila_r = rand() % tamanio;
        columna_r = rand() % tamanio;
        if (tablero_oculto[fila_r][columna_r] == 0) {
            tablero_oculto[fila_r][columna_r] = -1;
            minas_puestas++;
        }
    }
}

int contarBombas(int tablero_oculto[MAX][MAX], int tamanio, int f, int c) {
    int i, j, cantidad = 0;
    for (i = f-1; i <= f+1; i++)
        for (j = c-1; j <= c+1; j++)
            if (i >= 0 && i < tamanio && j >= 0 && j < tamanio)
                if (tablero_oculto[i][j] == -1)
                    cantidad++;
    return cantidad;
}

void revelar(int tablero_oculto[MAX][MAX], int tablero_jugador[MAX][MAX],
             int tamanio, int f, int c, int *reveladas) {
    int i, j;
    if (f < 0 || f >= tamanio || c < 0 || c >= tamanio)
        return;
    if (tablero_jugador[f][c] != 0 || tablero_oculto[f][c] == -1)
        return;
    tablero_oculto[f][c] = contarBombas(tablero_oculto, tamanio, f, c);
    tablero_jugador[f][c] = 1;
    (*reveladas)++;
    if (tablero_oculto[f][c] == 0) {
        for (i = f-1; i <= f+1; i++)
            for (j = c-1; j <= c+1; j++)
                revelar(tablero_oculto, tablero_jugador, tamanio, i, j, reveladas);
    }
}


void juego(char nombre[MAX_NOMBRE], int tamanio, int minas) {
    int tablero_oculto[MAX][MAX], tablero_jugador[MAX][MAX];
    int fila, columna, puntaje = 0, leidos;
    int reveladas = 0, fin = 0;
    char accion, letra;
    char aviso[60] = "";

    inicializar(tablero_oculto, tablero_jugador, tamanio, minas);
    while (!fin && reveladas < tamanio*tamanio-minas) {
        mostrar(tablero_oculto, tablero_jugador, tamanio, nombre, puntaje);
        if (aviso[0] != '\0') {
            printf("\n%s\n", aviso);
            aviso[0] = '\0';
        }
        printf("\nD = Descubrir | B = Poner/quitar bandera");
        printf("\nIngrese accion, fila y columna (ej. D4H): ");
        leidos = scanf(" %c %d %c", &accion, &fila, &letra);
        if (leidos == EOF)
            return;
        if (leidos != 3) {
            while (getchar() != '\n');
            sprintf(aviso, "Entrada incorrecta. Ejemplo: D4H");
            continue;
        }
        if (letra >= 'a' && letra <= 'z')
            letra = letra - 'a' + 'A';
        if (fila < 1 || fila > tamanio ||
            letra < 'A' || letra >= 'A' + tamanio) {
            sprintf(aviso, "Posicion incorrecta.");
            continue;
        }

        columna = letra - 'A';

        if (tablero_jugador[fila-1][columna] == 1) {
            sprintf(aviso, "Casilla ya descubierta.");
            continue;
        }
        if (accion == 'D' || accion == 'd') {
            if (tablero_jugador[fila-1][columna] == 2) {
                sprintf(aviso, "Tiene bandera: quitala primero con B.");
            } else if (tablero_oculto[fila-1][columna] == -1) {
                puntaje -= 500;
                fin = 1;
            } else {
                int anterior = reveladas;
                revelar(tablero_oculto, tablero_jugador, tamanio, fila-1, columna, &reveladas);
                puntaje += (reveladas - anterior) * 100;
            }
        }
        else if (accion == 'B' || accion == 'b') {
            if (tablero_jugador[fila-1][columna] == 2) {
                tablero_jugador[fila-1][columna] = 0;   /* quitar bandera */
                if (tablero_oculto[fila-1][columna] == -1)
                    puntaje -= 500;
                else
                    puntaje += 100;
            } else {
                tablero_jugador[fila-1][columna] = 2;
                if (tablero_oculto[fila-1][columna] == -1)
                    puntaje += 500;
                else
                    puntaje -= 100;
            }
        }
        else
            sprintf(aviso, "Accion incorrecta.");
    }
    mostrar(tablero_oculto, tablero_jugador, tamanio, nombre, puntaje);
    if (reveladas == tamanio*tamanio-minas)
        printf("\n¡GANASTE!\n");
    else
        printf("\n¡BOOM! Encontraste una bomba.\n");
    printf("Puntaje final: %d\n", puntaje);
    guardarRanking(nombre, puntaje);
    while (getchar() != '\n');   /* limpia el ENTER que dejó scanf */
    esperartecla();
}

#endif