#include "Mapa.h"
#include <GL/glut.h>
#include "../Utilidades/Constantes.h"

void DibujarZona(float r, float g, float b, int fila) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(0, fila * ALTURA_ZONA);
        glVertex2f(ANCHO, fila * ALTURA_ZONA);
        glVertex2f(ANCHO, (fila + 1) * ALTURA_ZONA);
        glVertex2f(0, (fila + 1) * ALTURA_ZONA);
    glEnd();
}

void Mapa::Dibujar() {
    // Fila 0 - Separador inferior (negro)
    DibujarZona(0.0f, 0.0f, 0.0f, 0);

    // Fila 1 - zona de inicio (verde oscuro)
    DibujarZona(0.5f, 0.0f, 0.5f, 1);

    // Fila 2 a 6 - carretera (gris oscuro)
    for (int i = 2; i <= 6; i++) {
        DibujarZona(0.1f, 0.1f, 0.1f, i);
    }

    // Fila 7 - zona segura (morado)
    DibujarZona(0.5f, 0.0f, 0.5f, 7);

    // Fila 8 a 12 - río (azul oscuro)
    for (int i = 8; i <= 12; i++) {
        DibujarZona(0.0f, 0.0f, 0.5f, i);
    }

    // Fila 13 - meta (verde oscuro)
    DibujarZona(0.0f, 0.4f, 0.0f, 13);

    // Cuevas negras sobre la meta
    float espacio = ANCHO / 6.0f;
    float margenX = espacio * 0.20f;
    float anchoCueva = espacio * 0.6f;
    float altoCueva = ALTURA_ZONA * 0.9f;
    float y = 13 * ALTURA_ZONA;

    glColor3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 6; i++) {
        float x = i * espacio + margenX;
        glBegin(GL_QUADS);
            glVertex2f(x, y);
            glVertex2f(x + anchoCueva, y);
            glVertex2f(x + anchoCueva, y + altoCueva);
            glVertex2f(x, y + altoCueva);
        glEnd();
    }

    // Fila 14 - Separador superior (negro)
    DibujarZona(0.0f, 0.0f, 0.0f, 14);
}








