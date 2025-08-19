#include "RanaCuevita.h"
#include <GL/glut.h>
#include <fstream>
#include <string>

// Constructor por defecto (2 parámetros)
RanaCuevita::RanaCuevita(float x, float y) {
    this->x = x;
    this->y = y;
    this->tamanioPixel = 2.0f;
    this->rutaArchivo = "Rana_Cueba.txt";
}

// ? Constructor adicional con tamaño personalizado
RanaCuevita::RanaCuevita(float x, float y, float tamanio) {
    this->x = x;
    this->y = y;
    this->tamanioPixel = tamanio;
    this->rutaArchivo = "Rana_Cueba.txt";
}

void RanaCuevita::Dibujar() const {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) return;

    glPushMatrix();
    std::string linea;
    int fila = 0;

    while (std::getline(archivo, linea)) {
        for (int col = 0; col < linea.length(); col++) {
            switch (linea[col]) {
                case 'Y': glColor3f(1.0f, 1.0f, 0.0f); break; // Amarillo
                case 'G': glColor3f(0.0f, 1.0f, 0.0f); break; // Verde
                case 'V': glColor3f(0.0f, 0.5f, 0.0f); break; // Verde oscuro
                case 'N': glColor3f(0.0f, 0.0f, 0.0f); break; // Negro
                case 'W': glColor3f(1.0f, 1.0f, 1.0f); break; // Blanco
                default: continue;
            }

            float pixelX = x + col * tamanioPixel;
            float pixelY = y + (10 - fila) * tamanioPixel; // Invertido verticalmente

            glBegin(GL_QUADS);
                glVertex2f(pixelX, pixelY);
                glVertex2f(pixelX + tamanioPixel, pixelY);
                glVertex2f(pixelX + tamanioPixel, pixelY + tamanioPixel);
                glVertex2f(pixelX, pixelY + tamanioPixel);
            glEnd();
        }
        fila++;
    }

    archivo.close();
    glPopMatrix();
}

