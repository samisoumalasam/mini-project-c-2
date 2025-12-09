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
    ppm->mandel = new_mandel(width,height,X_MIN,Y_MIN,SCALE);
}

void deletePPM(PPM *ppm) {
    // free(ppm->header);
    free(ppm->mandel.convrg);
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

int getConvergence(int x, int y, int width, int height) {
    double complex Z = mapPixelToComplex(x, y, width, height);

    // 2. Calcul de la valeur de convergence 'c'
    return convergence(Z)*10;
}

void generateFractal(PPM *ppm) {
    int width = ppm->width;
    int height = ppm->height;

    // Balayage et calcul de couleur pour chaque pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            int currentConvergence = getConvergence(x, y, width, height);

            // Écriture de la couleur du pixel dans le tableau
            int index = y * width + x;
            ppm->mandel.convrg[index] = currentConvergence;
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


#pragma region tp2
pxl palette(int c) {
    pxl response;
    float range = (float)(c % 1785) / 255.0f;
    int CMod = c % 255;

    if (range <=1) {
        response.r = CMod;
        response.g = 0;
        response.b = 0;
    } else if (range <= 2) {
        response.r = 255;
        response.g = CMod;
        response.b = 0;
    } else if (range < 3) {
        response.r = 255-CMod;
        response.g = 255;
        response.b = 0;
    } else if (range < 4) {
        response.r = 0;
        response.g = 255;
        response.b = CMod;
    } else if (range < 5) {
        response.r = 0;
        response.g = 255 - CMod;
        response.b = 255;
    } else if (range < 6) {
        response.r = CMod;
        response.g = 0;
        response.b = 255;
    } else if (range < 7) {
        response.r = 255;
        response.g = 0;
        response.b = 255 - CMod;
    } else {
        response.r = 0;
        response.g = 0;
        response.b = 0;
    }

    return response;
}

mandel_pic new_mandel(int width, int height,double Xmin,double YMin, double scale) {
    mandel_pic response;
    response.width = width;
    response.height = height;
    response.Xmin = Xmin;
    response.Ymin = YMin;
    response.scale = scale;
    response.Xmax = Xmin + (3.0*scale);
    response.Ymax = YMin + (3.0*scale*height/width);
    response.pixWidth = scale * 3.0 / width;
    response.convrg = malloc(width * height*sizeof(int));
    if (response.convrg == NULL) {
        fprintf(stderr, "malloc failed in new_mandel\n");
        // set safe defaults
        response.width = response.height = 0;
    }
    return response;

}

#pragma endregion tp2

