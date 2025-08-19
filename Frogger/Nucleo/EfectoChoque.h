#pragma once
#include <string>

class EfectoChoque {
public:
    void Activar(float x, float y, float duracionSeg = 1.8f);
    void Activar(float x, float y, float escala, float duracionSeg);

    void Actualizar();
    void Dibujar();

    bool EstaActivo() const { return m_activo; }

    // Escalado global (se usa para futuras activaciones)
    void SetEscala(float escala);
    float GetEscala() const { return m_escala; }

private:
    bool  m_activo   = false;
    float m_x        = 0.0f;
    float m_y        = 0.0f;
    float m_escala   = 1.0f;   // << valor por defecto

    float m_duracion = 1.8f;
    int   m_t0Ms     = 0;

    int   m_blinkMs  = 80;
    std::string m_ruta = "Choque.txt";
};

