//
// Created by pascal on 28/11/2025.
//

#ifndef MINI_PROJECT_C_1_UTILS_H
#define MINI_PROJECT_C_1_UTILS_H
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <stdio.h>

#pragma region const
// Définitions des constantes d'image
#define WIDTH 1920
#define HEIGHT 1080
#define X_MIN -2.0
#define Y_MIN -1.0
#define X_MAX 1.0
#define Y_MAX 1.0
#define NOM_FICHIER "testFrac1"

// Définitions des couleurs (pour la coloration)
#define C_R 0
#define C_B 0
#define MAX_ITER 100 // Max iteration for convergence function
#pragma endregion const

#pragma region pixelUtils

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pxl;

void initPXL(pxl *pixel,unsigned char r, unsigned char g, unsigned char b);

void makeAllUniqueColor(pxl *tabpixel, int sizeOfTab, pxl color);

#pragma endregion pixelUtils

#pragma region PPMUtils
typedef struct {
    char *header[2];
    // char separator;
    int width;
    int height;
    int maxValueColor;
    pxl *pixels;
}PPM ;

void initPPM(PPM *ppm, int width, int height);

void deletePPM(PPM *ppm);

void addPxl(PPM *ppm, pxl *pixel, int sizeOfPixel);

void drawCircle(PPM *ppm, int r);

#pragma endregion PPMUtils


#pragma region fractalUtils

int convergence(double complex Z);

pxl getPixelColor(int x, int y, int width, int height);
void generateFractal(PPM *ppm);
double complex mapPixelToComplex(int px, int py, int w, int h);


#pragma endregion fractalUtils

#endif //MINI_PROJECT_C_1_UTILS_H