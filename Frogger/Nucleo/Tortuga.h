#pragma once
#include <string>
#include <vector>

class Tortuga {
public:
    // Estados de animación
    enum class Fase { Emergiendo, EsperandoHundir, Hundiendo };

private:
    // Transformación / movimiento
    float x = 0.0f, y = 0.0f;
    float pixelSize = 2.3f;
    float velocidad = 2.0f;
    bool  haciaDerecha = false;

    // Sprite
    std::vector<std::string> sprite;
    int filas = 0;      // alto en celdas
    int colsMax = 0;    // ancho máximo en celdas (fila más larga)

    // Animación opcional (aparecer/esperar/hundirse)
    bool  animActiva = false;
    Fase  fase = Fase::Emergiendo;
    int   etapa = 0;               // radio “dibujado” desde el centro (en celdas)
    int   esperaContador = 0;
    int   maxEsperaEmergido = 12;  // frames en superficie antes de hundirse
    int   maxEsperaHundido = 12;   // frames bajo el agua antes de emerger

    // Helpers
    void cargarSprite(const std::string& ruta);
    void asignarColor(char c);

public:
    // Constructores
    Tortuga(float x, float y, float pixelSize, bool haciaDerecha);
    Tortuga(float x, float y, float pixelSize, bool haciaDerecha, float velocidad);

    // Lógica
    void Actualizar();     // avanza animación y mueve en X (wrap)
    void Dibujar();        // pinta según animación

    // Animación
    void  SetAnimActiva(bool on) { animActiva = on; }
    bool  EsPisable() const;      // true si no está hundiéndose/hundida

    // Posición / dirección
    float GetX() const { return x; }
    float GetY() const { return y; }
    void  SetX(float nx) { x = nx; }
    void  SetY(float ny) { y = ny; }
    bool  DireccionDerecha() const { return haciaDerecha; }
    bool  VaHaciaLaDerecha() const { return haciaDerecha; } // alias compat
    void  SetDireccionDerecha(bool d) { haciaDerecha = d; }

    // Velocidad
    float GetVelocidad() const { return velocidad; }
    void  SetVelocidad(float v) { velocidad = v; }

    // Tamaño útil para layout/colisiones
    float GetPixelSize() const { return pixelSize; }
    void  SetPixelSize(float ps) { pixelSize = ps; }
    float GetAnchoVisualPx() const { return colsMax * pixelSize; } // ancho del sprite
    float GetAltoVisualPx()  const { return filas   * pixelSize; } // alto del sprite
    float GetLargoMovimientoPx() const { return filas * pixelSize; } // útil al rotar
};

