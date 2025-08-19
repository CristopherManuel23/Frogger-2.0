#include "Auto.h"
#include <GL/glut.h>
#include <fstream>
#include <unordered_map>
#include "../Utilidades/Constantes.h"

// Estructura local para color (solo en este .cpp)
struct Color { float r, g, b; Color(float r=0,float g=0,float b=0):r(r),g(g),b(b){} };

// ---- Constructores ----
Auto::Auto(float x, float y, float velocidad, bool derecha)
    : x(x), y(y), velocidad(velocidad), haciaDerecha(derecha),
      rutaSprite("AutoDefault.txt"), tamanioPixel(2.2f) {}

Auto::Auto(float x, float y, float velocidad, bool derecha,
           const std::string& rutaSprite, float tamanioPixel)
    : x(x), y(y), velocidad(velocidad), haciaDerecha(derecha),
      rutaSprite(rutaSprite), tamanioPixel(tamanioPixel) {}

// ---- Actualizar ----
void Auto::Actualizar() {
    x += (haciaDerecha ? velocidad : -velocidad);

    const float margen = 300.0f;
    if (x > ANCHO + margen) x = -margen;
    if (x < -margen)        x = ANCHO + margen;
}

// ---- Dibujar ----
void Auto::Dibujar() {
    // Si no existe, salimos
    std::ifstream probe(rutaSprite.c_str());
    if (!probe.is_open()) return;
    probe.close();

    // Mapa de colores
    const std::unordered_map<char, Color> colorMap = {
        {'G',{0.75f,1.00f,0.65f}}, {'S',{0.85f,0.85f,0.27f}},
        {'Y',{1.00f,1.00f,0.00f}}, {'N',{0.00f,0.00f,0.00f}},
        {'W',{1.00f,1.00f,1.00f}}, {'B',{0.00f,0.00f,1.00f}},
        {'R',{1.00f,0.00f,0.00f}}, {'M',{1.00f,0.00f,1.00f}},
        {'O',{0.25f,0.25f,0.10f}}, {'P',{0.30f,0.15f,0.10f}},
        {'Q',{0.45f,0.25f,0.15f}}, {'F',{1.00f,1.00f,0.00f}},
        {'I',{0.60f,0.90f,0.80f}}, {'T',{0.20f,0.20f,0.20f}},
        {'L',{0.40f,0.40f,0.40f}}, {'E',{0.80f,0.80f,0.80f}},
        {'Z',{0.00f,0.00f,0.00f}}, {'D',{0.40f,0.00f,0.00f}},
        {'r',{1.00f,0.40f,0.40f}}, {'K',{0.00f,0.00f,0.30f}},
        {'C',{0.10f,0.30f,1.00f}}, {'A',{0.60f,0.70f,0.80f}},
        {'J',{0.80f,0.20f,0.40f}}, {'H',{0.85f,0.30f,0.50f}},
        {'X',{0.40f,0.10f,0.10f}}, {'U',{0.40f,0.75f,0.60f}},
    };

    // Medidas del sprite (ancho/alto en celdas)
    std::ifstream temp(rutaSprite.c_str());
    std::string linea;
    int anchoSprite = 0, altoSprite = 0;
    while (std::getline(temp, linea)) {
        if ((int)linea.length() > anchoSprite) anchoSprite = (int)linea.length();
        altoSprite++;
    }
    temp.close();

    glPushMatrix();
    glTranslatef(x, y, 0);

    // Rotación según dirección
    if (haciaDerecha) {
        glRotatef(-90.f, 0,0,1);
        glTranslatef(-altoSprite * tamanioPixel, 0, 0);
    } else {
        glRotatef(90.f, 0,0,1);
        glTranslatef(0, -anchoSprite * tamanioPixel, 0);
    }

    // Dibujado
    std::ifstream spriteFile(rutaSprite.c_str());
    int fila = 0;
    while (std::getline(spriteFile, linea)) {
        for (int col = 0; col < (int)linea.length(); ++col) {
            const char c = linea[col];
            auto it = colorMap.find(c);
            if (c == '_' || it == colorMap.end()) continue;

            const Color& color = it->second;
            glColor3f(color.r, color.g, color.b);

            const float px = col * tamanioPixel;
            const float py = -fila * tamanioPixel;

            glBegin(GL_QUADS);
                glVertex2f(px,                py);
                glVertex2f(px + tamanioPixel, py);
                glVertex2f(px + tamanioPixel, py + tamanioPixel);
                glVertex2f(px,                py + tamanioPixel);
            glEnd();
        }
        fila++;
    }
    spriteFile.close();

    glPopMatrix();
}

// ---- Getters básicos ----
float Auto::GetX() const { return x; }
float Auto::GetY() const { return y; }
bool  Auto::DireccionDerecha() const { return haciaDerecha; }
std::string Auto::GetRutaSprite() const { return rutaSprite; }
float Auto::GetTamanioPixel() const { return tamanioPixel; }

