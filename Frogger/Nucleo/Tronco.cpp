#include "Tronco.h"
#include <GL/glut.h>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include "../Utilidades/Constantes.h"

Tronco::Tronco(float x_, float y_, float vel, bool derecha_,
               const std::string& ruta, float pixel)
    : x(x_), y(y_), velocidad(vel), haciaDerecha(derecha_),
      rutaSprite(ruta), tamanioPixel(pixel) {}

void Tronco::Actualizar() {
    // Movimiento horizontal con wrap
    x += velocidad * (haciaDerecha ? 1.f : -1.f);

    const float margen = 300.f;
    if (x > ANCHO + margen) x = -margen;
    if (x < -margen)        x = ANCHO + margen;
}

void Tronco::Dibujar() {
    std::ifstream f(rutaSprite.c_str());
    if (!f.is_open()) return;

    std::vector<std::string> sprite;
    std::string linea;
    while (std::getline(f, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back(); // CRLF
        if (!linea.empty()) sprite.push_back(linea);
    }
    f.close();
    if (sprite.empty()) return;

    // Colores del sprite (caracter -> RGB)
    static const std::map<char, std::vector<float>> colorMap = {
        {'P',{0.29f, 0.11f, 0.08f}}, // marrón oscuro
        {'Q',{0.45f, 0.24f, 0.16f}}, // marrón medio
        {'X',{0.83f, 0.64f, 0.44f}}, // marrón claro
        {'N',{0.95f, 0.83f, 0.65f}}, // muy claro
    };

    glPushMatrix();
    glTranslatef(x, y, 0.f);

    for (int fila = 0; fila < (int)sprite.size(); ++fila) {
        const std::string& row = sprite[fila];
        const int cols = (int)row.size();
        for (int col = 0; col < cols; ++col) {
            const char c = row[col];
            auto it = colorMap.find(c);
            if (c == '_' || it == colorMap.end()) continue;

            const std::vector<float>& rgb = it->second;
            glColor3f(rgb[0], rgb[1], rgb[2]);

            const float px = col * tamanioPixel;
            const float py = -fila * tamanioPixel;

            glBegin(GL_QUADS);
                glVertex2f(px,                py);
                glVertex2f(px + tamanioPixel, py);
                glVertex2f(px + tamanioPixel, py + tamanioPixel);
                glVertex2f(px,                py + tamanioPixel);
            glEnd();
        }
    }

    glPopMatrix();
}

float Tronco::GetX() const { return x; }
float Tronco::GetY() const { return y; }
bool  Tronco::DireccionDerecha() const { return haciaDerecha; }
float Tronco::GetVelocidad() const { return velocidad; }

