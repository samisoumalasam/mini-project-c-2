//
// Created by pascal on 28/11/2025.
//

#include "main.h"

#include <stdio.h>

int main() {
    int width = WIDTH;
    int height = HEIGHT;

    // 1. Initialisation de l'image
    PPM image;
    initPPM(&image, width, height);

    // 2. Génération de la fractale (balayage, calcul, coloration)
    generateFractal(&image);

    // 3. Écriture de l'image dans le fichier PPM
    generateImage(&image);

    // 4. Nettoyage de la mémoire
    deletePPM(&image);

    return 0;

}
void generateImage(PPM *ppm) {
    FILE *file = fopen("/home/pascal/cours/projet/mini-project-c-1/"NOM_FICHIER".ppm", "wb");

    if (file == NULL) return;

    // Header
    fprintf(file, "P6\n%d %d\n%d\n",
            ppm->width, ppm->height, ppm->maxValueColor);

    // Pixels
    fwrite(ppm->pixels, sizeof(pxl), ppm->width * ppm->height, file);

    fclose(file);
}





