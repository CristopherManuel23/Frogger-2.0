#include "Tortuga.h"
#include <GL/glut.h>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cmath>
#include "../Utilidades/Constantes.h"

// --------------------- Constructores ---------------------
Tortuga::Tortuga(float x_, float y_, float pixelSize_, bool haciaDerecha_)
    : x(x_), y(y_), pixelSize(pixelSize_), velocidad(2.0f), haciaDerecha(haciaDerecha_) {
    cargarSprite("Tortuga.txt");
}

Tortuga::Tortuga(float x_, float y_, float pixelSize_, bool haciaDerecha_, float velocidad_)
    : x(x_), y(y_), pixelSize(pixelSize_), velocidad(velocidad_), haciaDerecha(haciaDerecha_) {
    cargarSprite("Tortuga.txt");
}

// --------------------- Helpers ---------------------
void Tortuga::cargarSprite(const std::string& ruta) {
    sprite.clear();
    filas = 0;
    colsMax = 0;

    std::ifstream f(ruta.c_str());
    if (!f.is_open()) {
        std::cerr << "[ERROR] No se pudo abrir: " << ruta << "\n";
        return;
    }
    std::string linea;
    while (std::getline(f, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back(); // soporta CRLF
        if (!linea.empty()) {
            sprite.push_back(linea);
            colsMax = std::max<int>(colsMax, (int)linea.size());
        }
    }
    filas = (int)sprite.size();
}

void Tortuga::asignarColor(char c) {
    if (c == 'N') glColor3f(0.1f, 0.1f, 0.1f);
    else if (c == 'G') glColor3f(0.0f, 1.0f, 0.0f);
    else if (c == 'R') glColor3f(1.0f, 0.0f, 0.0f);
    else if (c == 'B') glColor3f(1.0f, 0.4f, 0.4f);
}

// Segura si animación desactivada, o si no está en fase hundiéndose
bool Tortuga::EsPisable() const {
    if (!animActiva) return true;
    return (fase != Fase::Hundiendo);
}

// --------------------- Actualizar ---------------------
void Tortuga::Actualizar() {
    // Movimiento horizontal + wrap
    x += (haciaDerecha ? velocidad : -velocidad);
    const float margen = 300.0f;
    if (x > ANCHO + margen) x = -margen;
    if (x < -margen)        x = ANCHO + margen;

    // Animación (opcional)
    if (!animActiva || filas == 0 || colsMax == 0) return;

    const int centroCol  = colsMax / 2;
    const int centroFila = filas   / 2;
    const float maxDist = std::sqrt((float)(centroCol*centroCol + centroFila*centroFila));

    switch (fase) {
        case Fase::Emergiendo:
            if (etapa < (int)maxDist) etapa++;
            else {
                if (++esperaContador >= maxEsperaEmergido) {
                    esperaContador = 0;
                    fase = Fase::EsperandoHundir;
                }
            }
            break;

        case Fase::EsperandoHundir:
            if (++esperaContador >= 6) {      // pequeño delay antes de hundir
                esperaContador = 0;
                fase = Fase::Hundiendo;
                etapa = (int)maxDist;
            }
            break;

        case Fase::Hundiendo:
            if (etapa > 0) etapa--;
            else {
                if (++esperaContador >= maxEsperaHundido) {
                    esperaContador = 0;
                    etapa = 0;
                    fase = Fase::Emergiendo;
                }
            }
            break;
    }
}

// --------------------- Dibujar ---------------------
void Tortuga::Dibujar() {
    if (filas == 0 || colsMax == 0) return;

    glPushMatrix();
    glTranslatef(x, y, 0);

    // Rotación por dirección (igual a tu lógica)
    if (haciaDerecha) {
        glRotatef(-90.f, 0.f, 0.f, 1.f);
        glTranslatef(-filas * pixelSize, 0.f, 0.f);
    } else {
        glRotatef( 90.f, 0.f, 0.f, 1.f);
        glTranslatef(0.f, -colsMax * pixelSize, 0.f);
    }

    const int centroCol  = colsMax / 2;
    const int centroFila = filas   / 2;

    for (int fila = 0; fila < filas; ++fila) {
        const std::string& row = sprite[fila];
        const int cols = (int)row.size();

        for (int col = 0; col < cols; ++col) {
            char ch = row[col];
            if (ch == '_' || ch == ' ') continue;

            bool visible = true;
            if (animActiva) {
                const int dx = col - centroCol;
                const int dy = fila - centroFila;
                const float dist = std::sqrt((float)(dx*dx + dy*dy));
                if      (fase == Fase::Emergiendo)      visible = (dist <= etapa);
                else if (fase == Fase::EsperandoHundir) visible = true;
                else if (fase == Fase::Hundiendo)       visible = (dist <= etapa);
            }
            if (!visible) continue;

            asignarColor(ch);

            const float px = col * pixelSize;
            const float py = -fila * pixelSize;

            glBegin(GL_QUADS);
                glVertex2f(px,               py);
                glVertex2f(px + pixelSize,   py);
                glVertex2f(px + pixelSize,   py + pixelSize);
                glVertex2f(px,               py + pixelSize);
            glEnd();
        }
    }

    glPopMatrix();
}

