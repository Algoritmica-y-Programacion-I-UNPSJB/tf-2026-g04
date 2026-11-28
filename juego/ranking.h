#ifndef RANKING_H
#define RANKING_H

void guardarRanking(char nombre[], int puntaje) {
    FILE *archivo = fopen("ranking.txt", "a");
    if (archivo == NULL)
        return;
    fprintf(archivo, "%s %d\n", nombre, puntaje);
    fclose(archivo);
}

#endif