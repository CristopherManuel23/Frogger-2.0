#pragma once
#include <string>

class RanaCuevita {
private:
    float x, y;
    float tamanioPixel;
    std::string rutaArchivo;

public:
    RanaCuevita(float x_, float y_);
    RanaCuevita(float x_, float y_, float tamanio); // <-- AGREGA ESTA LÍNEA
    void Dibujar() const;
};


