#pragma once
#include <vector>
#include "../Nucleo/Auto.h"
#include "../Nucleo/Tronco.h"
#include "../Nucleo/RanaCuevita.h"
#include "../Nucleo/Tortuga.h"

class MotorJuego {
private:
    std::vector<Auto>       autos;
    std::vector<Tronco>     troncos;
    std::vector<Tortuga>    tortugas;
    std::vector<RanaCuevita> ranasFijas;
    bool cuevasOcupadas[6] = {false,false,false,false,false,false};

public:
    MotorJuego();

    void Actualizar();
    void Dibujar();

    // Devuelve referencias a los miembros (no temporales)
    std::vector<Auto>&        GetAutos();
    std::vector<Tronco>&      GetTroncos();
    std::vector<Tortuga>&     GetTortugas() { return tortugas; }

    // Cuevas
    bool CuevaEstaOcupada(int index) const;
    void OcuparCueva(int index);
    bool TodasCuevasLlenas() const;
    void ResetCuevas();

    // Ranas fijas
    void AgregarRanaFija(float x, float y);
    const std::vector<RanaCuevita>& GetRanasFijas() const;
    
    // ... dentro de class MotorJuego (zona public)
	void ScaleSpeeds(float factor);

};

