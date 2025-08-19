#pragma once
#include "../Nucleo/Auto.h"
#include "../Nucleo/Tronco.h"
#include "../Nucleo/Tortuga.h"
#include <vector>

class Colisiones {
public:
    static bool ColisionConAuto(float ranaX, float ranaY, const std::vector<Auto>& autos);
    static bool EstaSobreTronco(float& ranaX, float ranaY, const std::vector<Tronco>& troncos);
    static bool EstaSobreTortuga(float& ranaX, float ranaY,
                                 const std::vector<Tortuga>& tortugas, bool& hundida);
};

