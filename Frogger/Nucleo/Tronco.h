#pragma once
#include <string>

class Tronco {
private:
    float x, y;
    float velocidad;
    bool  haciaDerecha;
    std::string rutaSprite;
    float tamanioPixel;

public:
    // Constructor
    Tronco(float x, float y, float velocidad, bool derecha,
           const std::string& rutaSprite, float tamanioPixel);

    // Lógica
    void  Actualizar();
    void  Dibujar();

    // Getters básicos
    float GetX() const;
    float GetY() const;
    float GetVelocidad() const;
    bool  DireccionDerecha() const;

    // Para colisiones / utilidades
    std::string GetRutaSprite()   const { return rutaSprite; }
    float       GetTamanioPixel() const { return tamanioPixel; }

    // Opcionales por si los necesitas
    void  SetX(float nx) { x = nx; }
    void  SetY(float ny) { y = ny; }
    void  SetVelocidad(float v) { velocidad = v; }
    void  SetDireccionDerecha(bool d) { haciaDerecha = d; }
    void  ScaleVelocidad(float factor) { velocidad *= factor; }
};

