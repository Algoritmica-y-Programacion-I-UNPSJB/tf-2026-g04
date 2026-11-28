#ifndef INTERFAZ_H
#define INTERFAZ_H

#define LINEA 100
#define MAX_NOMBRE 20
#define MAX 15
#define SIMBOLO_OCULTA  "■"
#define SIMBOLO_BANDERA "▣"
#define SIMBOLO_VACIA   "□"
#define SIMBOLO_MINA    "*"


void esperartecla() {
    printf("\nPresione ENTER para volver al menu...");
    getchar();
}

void mostrarmenu() {
    system("clear");
    printf("\n       ----BUSCAMINAS----\n");
    printf("\n          1) Jugar");
    printf("\n          2) Ranking");
    printf("\n          3) Reglas");
    printf("\n          4) Salir\n");
}

void ranking() {
    char nombre[20];
    int puntaje;
    FILE *archivo = fopen("ranking.txt", "r");
    system("clear");
    if (archivo == NULL) {
        printf("Todavia no hay puntajes registrados.\n");
        return;
    }
    printf("------- RANKING -------\n\n");
    while (fscanf(archivo, "%19s %d", nombre, &puntaje) == 2)
        printf("%s ........ %d\n", nombre, puntaje);
    fclose(archivo);
}

void reglas() {

    printf("REGLAS Y MODALIDAD:\n\t");
                printf("1) Durante el juego, el jugador debera indicar: accion y cordenada para elegir una casilla.\n");
                printf("\t- Ejemplo: D4H, B12A.\n\t");
                printf("  . Si la accion del jugador es destapar debe iniciar escribiendo:\"D\" y luego la cordenada.\n\t");
                printf("  . Si la accion del jugador es colocar o quitar una bandera inicia escribiedo:\"B\" y luego la cordenada.\n\t");
                printf("2) Cada numero indica las bombas cercanas.\n\t");
                printf("3) Si se descubre una bomba, termina el juego.\n\t");
                printf("4) Podes colocar banderas donde creas que hay bombas.\n");
                printf("\nPUNTAJES:\n\t");
                printf("+100 por descubrir una casilla libre.\n\t");
                printf("+500 por marcar una bomba.\n\t");
                printf("-100 por marcar una casilla libre.\n\t");
                printf("-500 por descubrir una bomba.\n");
}

void pedirnombre(char nombre[MAX_NOMBRE]) {
    system("clear");
    printf("Ingrese su nombre:\n");
    scanf("%19s", nombre);
    system("clear");
}

void dificultad(int *tablero, int *minas) {
    int opcion;
    do {
        system("clear");
        printf("------ DIFICULTAD ------\n");
        printf("1) Normal (10x10 - 10 minas)\n");
        printf("2) Dificil (15x15 - 30 minas)\n");
        printf("\nSeleccione dificultad: ");
        if (scanf("%d", &opcion) != 1) {
            opcion = 0;
            while (getchar() != '\n');
        }
        switch (opcion) {
            case 1:
                *tablero = 10;
                *minas = 10;
                break;
            case 2:
                *tablero = 15;
                *minas = 30;
                break;
            default:
                printf("Opcion incorrecta.\n");
                getchar();
        }
    } while (opcion != 1 && opcion != 2);
}

void mostrar(int tablero_oculto[MAX][MAX], int tablero_jugador[MAX][MAX], int tamanio, char nombre[MAX_NOMBRE], int puntaje) {
    int i, j;
    system("clear");
    printf("     ");
    for (j = 0; j < tamanio; j++)
        printf("%c ", 'A' + j);
    printf("\n");
    for (i = 0; i < tamanio; i++) {
        printf("%2d | ", i + 1);
        for (j = 0; j < tamanio; j++) {
            if (tablero_jugador[i][j] == 0)
                printf("%s ", SIMBOLO_OCULTA);
            else if (tablero_jugador[i][j] == 2)
                printf("%s ", SIMBOLO_BANDERA);
            else if (tablero_oculto[i][j] == 0)
                printf("%s ", SIMBOLO_VACIA);
            else
                printf("%d ", tablero_oculto[i][j]);
        }
        printf("\n");
    }
    printf("\nJugador: %s", nombre);
    printf("\nPuntaje: %d\n", puntaje);
}

#endif