#include "Rana.h"
#include <GL/glut.h>
#include <fstream>
#include "../Utilidades/Constantes.h"

Rana::Rana() {
    tamanioPixel = 4.0f;
    rutaArchivo = "ranaFinal.txt";
    x = 0.0f;
    y = 0.0f;
    enSalto = false;
    duracionSalto = 0.05f;
}

void Rana::Dibujar() {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) return;

    glPushMatrix();

    std::string linea; int fila = 0;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        const int cols = (int)linea.size();
        for (int col = 0; col < cols; ++col) {
            switch (linea[col]) {
                case 'Y': glColor3f(1.0f, 1.0f, 0.0f); break;
                case 'G': glColor3f(0.0f, 1.0f, 0.0f); break;
                case 'P': glColor3f(1.0f, 0.0f, 1.0f); break;
                default: continue;
            }
            float pixelX = x + col * tamanioPixel;
            float pixelY = y + (10 - fila) * tamanioPixel; // si tu sprite tiene otras filas, ajusta este 10
            glBegin(GL_QUADS);
                glVertex2f(pixelX, pixelY);
                glVertex2f(pixelX + tamanioPixel, pixelY);
                glVertex2f(pixelX + tamanioPixel, pixelY + tamanioPixel);
                glVertex2f(pixelX, pixelY + tamanioPixel);
            glEnd();
        }
        ++fila;
    }
    archivo.close();
    glPopMatrix();
    ActualizarAnimacion();
}


void Rana::ActualizarAnimacion() {
    if (enSalto) {
        float tiempoActual = static_cast<float>(clock()) / CLOCKS_PER_SEC;
        float tiempoInicio = static_cast<float>(tiempoSalto) / CLOCKS_PER_SEC;
        if ((tiempoActual - tiempoInicio) >= duracionSalto) {
            enSalto = false;
        }
    }
}

void Rana::IntentarSalto(float dx, float dy) {
    float tiempoActual = static_cast<float>(clock()) / CLOCKS_PER_SEC;
    float tiempoInicio = static_cast<float>(tiempoSalto) / CLOCKS_PER_SEC;

    float nuevoX = x + dx;
    float nuevoY = y + dy;

    const float minY = TAMANO_SALTO;                // fila 1
    const float maxY = TAMANO_SALTO * 14;           // fila 14
    const float minX = 0.0f;
    const float maxX = ANCHO - tamanioPixel * 15;

    if ((tiempoActual - tiempoInicio) >= duracionSalto) {
        if (nuevoX >= minX && nuevoX <= maxX &&
            nuevoY >= minY && nuevoY <= maxY) {
            x = nuevoX;
            y = nuevoY;
            enSalto = true;
            tiempoSalto = clock();
        }
    }
}

void Rana::MoverArriba()    { IntentarSalto(0, TAMANO_SALTO); }
void Rana::MoverAbajo()     { IntentarSalto(0, -TAMANO_SALTO); }
void Rana::MoverIzquierda() { IntentarSalto(-TAMANO_SALTO, 0); }
void Rana::MoverDerecha()   { IntentarSalto(TAMANO_SALTO, 0); }

float Rana::GetX() { return x; }
float Rana::GetY() { return y; }

void Rana::SetPosicion(float nuevaX, float nuevaY) {
    x = nuevaX;
    y = nuevaY;
}

