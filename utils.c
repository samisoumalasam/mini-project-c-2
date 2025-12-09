//
// Created by pascal on 28/11/2025.
//

#include "utils.h"
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <stdio.h>


#pragma region pixelUtils
void initPXL(pxl *pixel,unsigned char r, unsigned char g, unsigned char b) {
    pixel->r = r;
    pixel->g = g;
    pixel->b = b;
}

void makeAllUniqueColor(pxl *tabpixel,int sizeOfTab,  pxl color) {
    for (int i = 0; i < sizeOfTab; i++) {
        tabpixel[i] = color;
    }
}

#pragma endregion pixelUtils

#pragma region PPMUtils
void initPPM(PPM *ppm, int width, int height) {
    ppm->header[0] = "P";
    ppm->header[1] = "6";
    // ppm->header[2] = "\0";

    ppm->width = width;
    ppm->height = height;
    ppm->maxValueColor = 255;
    ppm->pixels = malloc(sizeof(pxl) * width * height);
}

void deletePPM(PPM *ppm) {
    // free(ppm->header);
    free(ppm->pixels);
}


void addPxl(PPM *ppm, pxl *pixel, int sizeOfPixel) {
    if (sizeOfPixel != ppm->width*ppm->height) {
        return;
    } else {
        for (int i = 0; i < sizeOfPixel; i++) {
            ppm->pixels[i] = pixel[i];
        }
    }
}

void drawCircle(PPM *ppm, int r) {
    int cx = ppm->width/2;
    int cy = ppm->height/2;

    pxl pixel;
    pixel.r = 0;
    pixel.g = 0;
    pixel.b = 0;
    for (int y = 0; y < ppm->height; y++) {
        for (int x = 0; x < ppm->width; x++) {
            int dx = x - cx;
            int dy = y - cy;

            if (dx*dx + dy*dy <= r*r) {
                ppm->pixels[y * ppm->width + x] = pixel;
            }

        }
    }
}
#pragma endregion PPMUtils

#pragma region fractalUtils

int convergence(double complex Z){
    double complex U = 0 + 0 * I; // z_0 = 0

    // Utiliser la constante définie
    for (int n = 1; n <= MAX_ITER; n++) {
        U = U * U + Z;            // z_{n+1} = z_n^2 + Z
        // Si la magnitude de U dépasse 2.0 (norme de divergence)
        if (cabs(U) >= 2.0) {
            return n;             // Suite divergente
        }
    }
    return 0; // Suite convergente (ou n'a pas divergé après MAX_ITER)
}

pxl getPixelColor(int x, int y, int width, int height) {
    double complex Z = mapPixelToComplex(x, y, width, height);

    // 2. Calcul de la valeur de convergence 'c'
    int c = convergence(Z);

    pxl currentPixel;

    if (c == 0) {
        // Intérieur du set (converge) -> Noir
        currentPixel.r = 255;
        currentPixel.g = 255;
        currentPixel.b = 255;
    } else {

        int scaledC = (int)(c * 255.0 / (MAX_ITER * 8.0));

        if (scaledC > 85) {
            scaledC = 85;
        }

        // Règle de coloration : (r, g, b) = (0, 3 * c', 255)
        currentPixel.r = C_R; // Composante constante 1 (0)
        currentPixel.g = (unsigned char)(3 * scaledC); // 3 * 'c' (mis à l'échelle)
        currentPixel.b = C_B; // Composante constante 2 (255)
    }

    return currentPixel;
}

void generateFractal(PPM *ppm) {
    int width = ppm->width;
    int height = ppm->height;

    // Balayage et calcul de couleur pour chaque pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            pxl currentPixel = getPixelColor(x, y, width, height);

            // Écriture de la couleur du pixel dans le tableau
            int index = y * width + x;
            ppm->pixels[index] = currentPixel;
        }
    }
}
double complex mapPixelToComplex(int px, int py, int w, int h) {

    double Cx = X_MIN + (X_MAX - X_MIN) * (double)px / (double)w;


    // Note : Y est inversé (y=0 en haut = Y_MAX ; y=h en bas = Y_MIN)
    double Cy = Y_MAX - (Y_MAX - Y_MIN) * (double)py / (double)h;

    return Cx + Cy * I;
}

#pragma endregion fractalUtils