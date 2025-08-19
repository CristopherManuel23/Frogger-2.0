#include "HUD.h"
#include <GL/glut.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include "../Utilidades/Constantes.h"

/* --- helpers ---
static bool LeerLinea(std::istream& in, std::string& linea) {
    if (!std::getline(in, linea)) return false;
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
    return true;
}*/

HUD::HUD() {
    vidas = 3;
    score = 0;
    nivel = 1;
    tiempoInicio = clock();
    tiempoRestante = 60.0f;
}

void HUD::Actualizar() { ActualizarTiempo(); }

void HUD::ActualizarTiempo() {
    const float ahora = static_cast<float>(clock()) / CLOCKS_PER_SEC;
    const float inicio = static_cast<float>(tiempoInicio) / CLOCKS_PER_SEC;
    tiempoRestante = 60.0f - (ahora - inicio);
    if (tiempoRestante < 0.0f) tiempoRestante = 0.0f;
}

void HUD::ReiniciarTiempo() { tiempoInicio = clock(); tiempoRestante = 60.0f; }
bool HUD::TiempoAgotado() const { return tiempoRestante <= 0.0f; }
bool HUD::SinVidas() const { return vidas <= 0; }

void HUD::PerderVida() {
    if (vidas > 0) vidas--;
    ReiniciarTiempo();
    ResetearFilaAvance();
}

void HUD::ReiniciarVidas() { vidas = 3; ReiniciarTiempo(); }
void HUD::SetVidas(int v) { vidas = v; }
void HUD::SetScore(int s) { score = s; }
int  HUD::GetVidas() const { return vidas; }
int  HUD::GetScore() const { return score; }
float HUD::GetTiempoRestante() const { return tiempoRestante; }

void HUD::Dibujar() { DibujarTexto(); DibujarBarraTiempo(); DibujarNivel(); }

void HUD::DibujarTextoEscalable(float x, float y, float escala, const std::string& texto) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(escala, escala, 1.0f);
    for (char c : texto) glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
    glPopMatrix();
}

void HUD::DibujarTexto() {
    // vidas como ranitas
    const float inicioX = 5.0f, y = 40.0f, escala = 2.0f;
    for (int i = 0; i < vidas; ++i) {
        DibujarRanaComoVida(inicioX + i * (15.0f * escala + 5.0f), y, escala);
    }
    // TIME
    DibujarTextoTIME(ANCHO - 75.0f, 45.0f, 1.2f);
    // SCORE (palabra)
    DibujarTextoScore(30.0f, ALTO - 20.0f, 1.2f);
    // SCORE (número)
    std::stringstream ss; ss << score;
    glColor3f(1.0f, 1.0f, 1.0f);
    DibujarTextoEscalable(130.0f, ALTO - 46.0f, 0.2f, ss.str());
}

void HUD::DibujarBarraTiempo() {
    const float anchoBarra = 360.0f, altoBarra = 30.0f;
    const float x = ANCHO - anchoBarra - 90.0f, y = 15.0f;

    float p = tiempoRestante / 60.0f;
    if (p < 0.0f) p = 0.0f; if (p > 1.0f) p = 1.0f;

    const float anchoVerde = anchoBarra * p;
    float r,g,b;
    if (tiempoRestante <= 20.0f) { r=1; g=0; b=0; }
    else {
        r = 2.0f * (1.0f - p); if (r > 1.0f) r = 1.0f;
        g = 2.0f * p;          if (g > 1.0f) g = 1.0f;
        b = 0.0f;
    }

    glColor3f(r,g,b);
    glBegin(GL_QUADS);
        glVertex2f(x + (anchoBarra - anchoVerde), y);
        glVertex2f(x + anchoBarra,                 y);
        glVertex2f(x + anchoBarra,                 y + altoBarra);
        glVertex2f(x + (anchoBarra - anchoVerde), y + altoBarra);
    glEnd();
}

void HUD::DibujarRanaComoVida(float x, float y, float escala) {
    std::ifstream archivo("ranaFinal.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir ranaFinal.txt\n";
        return;
    }
    std::string linea; int fila = 0;
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(escala, escala, 1.0f);
    while (LeerLinea(archivo, linea)) {
        const int cols = (int)linea.size();
        for (int col = 0; col < cols; ++col) {
            switch (linea[col]) {
                case 'Y': glColor3f(1,1,0); break;
                case 'G': glColor3f(0,1,0); break;
                case 'P': glColor3f(1,0,1); break;
                default: continue;
            }
            float px = (float)col, py = (float)(-fila);
            glBegin(GL_QUADS);
                glVertex2f(px, py);
                glVertex2f(px+1, py);
                glVertex2f(px+1, py-1);
                glVertex2f(px,   py-1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix(); archivo.close();
}

void HUD::DibujarTextoTIME(float x, float y, float escala) {
    std::ifstream archivo("Time.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir Time.txt\n";
        return;
    }
    std::string linea; int fila = 0;
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(escala, escala, 1.0f);
    while (LeerLinea(archivo, linea)) {
        const int cols = (int)linea.size();
        for (int col = 0; col < cols; ++col) {
            switch (linea[col]) {
                case 'G': glColor3f(0,1,0); break;
                case 'N': glColor3f(1.0f,0.94f,0.50f); break;
                case 'D': glColor3f(0.38f,0.56f,0.25f); break;
                case 'Y': glColor3f(1.0f,0.94f,0.50f); break;
                default: continue;
            }
            glBegin(GL_QUADS);
                glVertex2f((float)col,      (float)-fila);
                glVertex2f((float)col + 1, (float)-fila);
                glVertex2f((float)col + 1, (float)-fila - 1);
                glVertex2f((float)col,      (float)-fila - 1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix(); archivo.close();
}

void HUD::DibujarGameOver(float x, float y, float escala) {
    std::ifstream archivo("Game_Over.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir Game_Over.txt\n";
        return;
    }
    std::string linea; int fila = 0;
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(escala, escala, 1.0f);
    while (LeerLinea(archivo, linea)) {
        const int cols = (int)linea.size();
        for (int col = 0; col < cols; ++col) {
            switch (linea[col]) {
                case 'Y': glColor3f(1,1,0); break;
                case 'R': glColor3f(1,0,0); break;
                case 'N': glColor3f(1,1,1); break;
                case 'W': glColor3f(0,0,0); break;
                default: continue;
            }
            glBegin(GL_QUADS);
                glVertex2f((float)col,      (float)-fila);
                glVertex2f((float)col + 1, (float)-fila);
                glVertex2f((float)col + 1, (float)-fila - 1);
                glVertex2f((float)col,      (float)-fila - 1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix(); archivo.close();
}

void HUD::DibujarTextoScore(float x, float y, float escala) {
    std::ifstream archivo("Score.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir Score.txt\n";
        return;
    }
    std::string linea; int fila = 0;
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(escala, escala, 1.0f);
    while (LeerLinea(archivo, linea)) {
        const int cols = (int)linea.size();
        for (int col = 0; col < cols; ++col) {
            switch (linea[col]) {
                case 'G': glColor3f(0,1,0); break;
                case 'N': glColor3f(1.0f,0.94f,0.50f); break;
                case 'D': glColor3f(0.38f,0.56f,0.25f); break;
                case 'Y': glColor3f(1.0f,0.94f,0.50f); break;
                default: continue;
            }
            glBegin(GL_QUADS);
                glVertex2f((float)col,      (float)-fila);
                glVertex2f((float)col + 1, (float)-fila);
                glVertex2f((float)col + 1, (float)-fila - 1);
                glVertex2f((float)col,      (float)-fila - 1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix(); archivo.close();
}

// Nueva función para dibujar el sprite de nivel
void HUD::DibujarSpriteNivel(float x, float y, float escala) {
    std::ifstream archivo("Level.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir Nivel.txt\n";
        return;
    }
    std::string linea; int fila = 0;
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(escala, escala, 1.0f);
    while (LeerLinea(archivo, linea)) {
        const int cols = (int)linea.size();
        for (int col = 0; col < cols; ++col) {
            switch (linea[col]) {
                case 'G': glColor3f(0,1,0); break;
                case 'N': glColor3f(1.0f,0.94f,0.50f); break;
                case 'D': glColor3f(0.38f,0.56f,0.25f); break;
                case 'Y': glColor3f(1.0f,0.94f,0.50f); break;
                default: continue;
            }
            glBegin(GL_QUADS);
                glVertex2f((float)col,      (float)-fila);
                glVertex2f((float)col + 1, (float)-fila);
                glVertex2f((float)col + 1, (float)-fila - 1);
                glVertex2f((float)col,      (float)-fila - 1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix(); archivo.close();
}

void HUD::DibujarNivel() {
    // Estas son las variables que puedes ajustar para mover el sprite y el número
    // Por favor, cámbialas para encontrar la posición que mejor se adapte a tu juego.
    
    // Posición y escala para el sprite "NIVEL"
    const float xSprite = ANCHO - 90.0f; // Ajusta este valor para mover el sprite horizontalmente
    const float ySprite = ALTO - 25.0f;   // Ajusta este valor para mover el sprite verticalmente
    const float escalaSprite = 1.2f;      // Ajusta la escala del sprite

    // Posición y escala para el número de nivel
    const float xNumero = ANCHO - 115.0f;  // Ajusta este valor para mover el número horizontalmente
    const float yNumero = ALTO - 46.0f;   // Ajusta este valor para mover el número verticalmente
    const float escalaNumero = 0.2f;      // Ajusta la escala del número

    // 1. Dibujar el sprite de "Nivel"
    DibujarSpriteNivel(xSprite, ySprite, escalaSprite);

    // 2. Dibujar el número del nivel
    std::stringstream ss;
    ss << nivel;
    std::string txt = ss.str();
    glColor3f(1.0f, 1.0f, 1.0f);
    DibujarTextoEscalable(xNumero, yNumero, escalaNumero, txt);
}

void HUD::ActualizarScorePorAvance(float yRana) {
    const int filaActual = static_cast<int>(yRana / ALTURA_ZONA);
    if (filaActual > filaMaximaAlcanzada) {
        score += 10 * (filaActual - filaMaximaAlcanzada);
        filaMaximaAlcanzada = filaActual;
    }
}

void HUD::ResetearFilaAvance() { filaMaximaAlcanzada = 1; }

// Implementación del helper declarado en HUD.h
bool HUD::LeerLinea(std::istream& in, std::string& linea) {
    if (!std::getline(in, linea)) return false;
    if (!linea.empty() && linea.back() == '\r') linea.pop_back(); // CRLF
    return true;
}
