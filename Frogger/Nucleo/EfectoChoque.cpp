#include "EfectoChoque.h"
#include <GL/glut.h>
#include <fstream>

static bool LeerLinea(std::istream& in, std::string& linea) {
    if (!std::getline(in, linea)) return false;
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
    return true;
}

void EfectoChoque::Activar(float x, float y, float duracionSeg) {
    m_x = x;
    m_y = y;
    m_duracion = (duracionSeg > 0.f ? duracionSeg : 1.8f);
    m_t0Ms = glutGet(GLUT_ELAPSED_TIME);
    m_activo = true;
}

void EfectoChoque::Activar(float x, float y, float escala, float duracionSeg) {
    m_x = x;
    m_y = y;
    m_escala   = (escala > 0.f ? escala : m_escala);
    m_duracion = (duracionSeg > 0.f ? duracionSeg : 1.8f);
    m_t0Ms = glutGet(GLUT_ELAPSED_TIME);
    m_activo = true;
}

// ==== ÚNICO CAMBIO: aceptar cualquier escala positiva ====
void EfectoChoque::SetEscala(float escala) {
    if (escala > 0.0f) m_escala = escala;
}

void EfectoChoque::Actualizar() {
    if (!m_activo) return;
    const int now = glutGet(GLUT_ELAPSED_TIME);
    const int elapsed = now - m_t0Ms;
    if (elapsed >= (int)(m_duracion * 1000.0f)) m_activo = false;
}

void EfectoChoque::Dibujar() {
    if (!m_activo) return;

    const int now = glutGet(GLUT_ELAPSED_TIME);
    const int elapsed = now - m_t0Ms;
    const bool visible = ((elapsed / m_blinkMs) % 2) == 0;
    if (!visible) return;

    std::ifstream f(m_ruta.c_str());
    if (!f.is_open()) return;

    glPushMatrix();
    glTranslatef(m_x, m_y, 0.f);
    glScalef(m_escala, m_escala, 1.f);

    std::string linea; int fila = 0;
    while (LeerLinea(f, linea)) {
        for (int col = 0; col < (int)linea.size(); ++col) {
            const char c = linea[col];
            if (c == '_' || c == ' ') continue;

            if (c == 'R') glColor3f(1,0,0);
            else if (c == 'Y') glColor3f(1,1,0);
            else if (c == 'W') glColor3f(1,1,1);
            else glColor3f(1,0.5f,0.2f);

            glBegin(GL_QUADS);
                glVertex2f((float)col,      (float)-fila);
                glVertex2f((float)col + 1,  (float)-fila);
                glVertex2f((float)col + 1,  (float)-fila - 1);
                glVertex2f((float)col,      (float)-fila - 1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix();
    f.close();
}

