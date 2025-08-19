#pragma once
#include <string>
#include <ctime>

class HUD {
private:
    int vidas;
    int score = 0;
    int nivel = 1;    
    int filaMaximaAlcanzada = 1;    // ahora lo maneja el HUD internamente
    float tiempoRestante;
    clock_t tiempoInicio;

    // helper para leer líneas recortando CR en Windows
    static bool LeerLinea(std::istream& in, std::string& linea);
    
    void DibujarSpriteNivel(float x, float y, float escala); // <-- Nueva función

public:
    HUD();

    void Actualizar();
    void ActualizarTiempo();
    void ReiniciarTiempo();

    bool TiempoAgotado() const;
    bool SinVidas() const;
    void PerderVida();
    void ReiniciarVidas();

    void SetNivel(int n) { nivel = (n < 1 ? 1 : n); }
    int  GetNivel() const { return nivel; }
    void IncrementarNivel() { ++nivel; }
    void DibujarNivel();    
    
    void SetVidas(int v);
    void SetScore(int s);
    int  GetVidas() const;
    int  GetScore() const;
    float GetTiempoRestante() const;

    void Dibujar();
    void DibujarTexto();
    void DibujarBarraTiempo();
    void DibujarRanaComoVida(float x, float y, float escala);
    void DibujarTextoTIME(float x, float y, float escala);
    void DibujarGameOver(float x, float y, float escala);
    void DibujarTextoScore(float x, float y, float escala);
    void DibujarTextoEscalable(float x, float y, float escala, const std::string& texto);

    void ActualizarScorePorAvance(float yRana);
    void ResetearFilaAvance();
};
