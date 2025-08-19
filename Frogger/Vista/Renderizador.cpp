#include "Renderizador.h"
#include "../Nucleo/Mapa.h"
#include <GL/glut.h> // y esto...

Mapa mapa;

void Renderizador::DibujarTodo() {
    mapa.Dibujar();

    // ? Dibujar todas las ranas fijas en cuevas
    for (size_t i = 0; i < ranasCuevas.size(); ++i) {
        ranasCuevas[i].Dibujar();
    }
}

void Renderizador::AgregarRanaCueva(const Rana& rana) {
    ranasCuevas.push_back(rana);
}

void Renderizador::ResetRanasCuevas() {
    ranasCuevas.clear();
}

// Esto es del testo que se muestra en pantalla de ganaste. quitar mas adelante
void Renderizador::DibujarTextoEscalable(float x, float y, float escala, const std::string& texto) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(escala, escala, 1.0f);

    for (char c : texto) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
    }
    glPopMatrix();
}
