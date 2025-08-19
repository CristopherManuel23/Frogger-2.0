#pragma once
#include <string>
#include <ctime>

class Rana {
private:
    float x, y;
    float tamanioPixel;
    std::string rutaArchivo;
    bool enSalto;
    clock_t tiempoSalto;
    float duracionSalto;

public:
    Rana();
    void Dibujar();
    void MoverArriba();
    void MoverAbajo();
    void MoverIzquierda();
    void MoverDerecha();
    void IntentarSalto(float dx, float dy);
    void SetPosicion(float nuevaX, float nuevaY);
    float GetX();
    float GetY();
    void ActualizarAnimacion();
};

