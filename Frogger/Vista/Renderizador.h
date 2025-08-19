#include <vector>
#include "../Nucleo/Rana.h"
#include <string> // y esto...

class Renderizador {
private:
    std::vector<Rana> ranasCuevas;

public:
    void DibujarTodo();

    // ? Nuevos métodos:
    void AgregarRanaCueva(const Rana& rana);
    void ResetRanasCuevas();
    
    // Esto es del testo que se muestra en pantalla de ganaste. quitar mas adelante
    void DibujarTextoEscalable(float x, float y, float escala, const std::string& texto);
};

