#pragma once
#include <string>

class Auto {
private:
    float x, y;
    float velocidad;
    bool  haciaDerecha;

    std::string rutaSprite;
    float tamanioPixel;

public:
    // Ctors
    Auto(float x, float y, float velocidad, bool derecha);
    Auto(float x, float y, float velocidad, bool derecha,
         const std::string& rutaSprite, float tamanioPixel);

    // Lógica
    void Actualizar();
    void Dibujar();

    // Getters/Setters
    float        GetX() const;
    float        GetY() const;
    float        GetVelocidad() const { return velocidad; }
    void         SetVelocidad(float v) { velocidad = v; }
    bool         DireccionDerecha() const;
    bool         VaHaciaLosLados() const { return true; }
    std::string  GetRutaSprite() const;
    float        GetTamanioPixel() const;
};

