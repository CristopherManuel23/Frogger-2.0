#include "MotorJuego.h"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>
#include <fstream>
#include "../Utilidades/Constantes.h"

int obtenerAnchoVisual(const std::string& ruta) {
    std::ifstream file(ruta);
    std::string linea;
    int maxColumnas = 0;
    while (std::getline(file, linea)) {
        if (linea.length() > maxColumnas) {
            maxColumnas = linea.length();
        }
    }
    file.close();
    return static_cast<int>(maxColumnas * 2.2f);
}


MotorJuego::MotorJuego() {
    srand(static_cast<unsigned>(time(0)));

    for (int i = 0; i < 6; ++i) {
        cuevasOcupadas[i] = false;
    }

   float tam = 2.2f;

	// --- Fila 2: F1_Rojoo.txt ---
	{
	    std::string ruta = "F1_Roza.txt";
	    float y = ALTURA_ZONA * 2 + 2.0f;
	    float separacion = 260.0f;
	    float velocidad = 4.2f;
	    bool derecha = false;
		
		float tam = 2.0f; // ?? Aumentado desde 2.2
	    int ancho = obtenerAnchoVisual(ruta);
	    float xInicial = derecha ? -100.0f : ANCHO + 100.0f;
	
	    for (int i = 0; i < 3; ++i) {
	        float x = derecha
	            ? xInicial + i * (ancho + separacion)
	            : xInicial - i * (ancho + separacion);
	        autos.emplace_back(x, y, velocidad, derecha, ruta, tam);
	    }
	}
	
	// --- Fila 3: Camioneta.txt ---
	{
	    std::string ruta = "Camioneta.txt";
	    float y = ALTURA_ZONA * 3 - 38.0f;
	    float separacion = 180.0f;
	    float velocidad = 4.2f;
	    bool derecha = true;
		
		float tam = 2.0f; // ?? Aumentado desde 2.2
	    int ancho = obtenerAnchoVisual(ruta);
	    float xInicial = derecha ? -100.0f : ANCHO + 100.0f;
	
	    for (int i = 0; i < 3; ++i) {
	        float x = derecha
	            ? xInicial + i * (ancho + separacion)
	            : xInicial - i * (ancho + separacion);
	        autos.emplace_back(x, y, velocidad, derecha, ruta, tam);
	    }
	}
	
	// --- Fila 4: Carro_Blanco.txt ---
	{
	    std::string ruta = "Carro_Verde.txt";
	    float y = ALTURA_ZONA * 4 + 5.0f;
	    float separacion = 200.0f;
	    float velocidad = 3.0f;
	    bool derecha = false;
		
		float tam = 2.0f; // ?? Aumentado desde 2.2
	    int ancho = obtenerAnchoVisual(ruta);
	    float xInicial = derecha ? -100.0f : ANCHO + 100.0f;
	
	    for (int i = 0; i < 3; ++i) {
	        float x = derecha
	            ? xInicial + i * (ancho + separacion)
	            : xInicial - i * (ancho + separacion);
	        autos.emplace_back(x, y, velocidad, derecha, ruta, tam);
	    }
	}
	
	// --- Fila 5: F1_Azul.txt ---
	{
	    std::string ruta = "F1_Amarillo.txt";
	    float y = ALTURA_ZONA * 5 - 40.0f;
	    float separacion = 210.0f;
	    float velocidad = 4.5f;
	    bool derecha = true;
		
		float tam = 2.0f; // ?? Aumentado desde 2.2
	    int ancho = obtenerAnchoVisual(ruta);
	    float xInicial = derecha ? -100.0f : ANCHO + 100.0f;
	
	    for (int i = 0; i < 3; ++i) {
	        float x = derecha
	            ? xInicial + i * (ancho + separacion)
	            : xInicial - i * (ancho + separacion);
	        autos.emplace_back(x, y, velocidad, derecha, ruta, tam);
	    }
	}
	
	// --- Fila 6: Camion.txt ---
	{
	    std::string ruta = "Camion.txt";
	    float y = ALTURA_ZONA * 6 + 8.0f;
	    float separacion = 300.0f;
	    float velocidad = 3.2f;
	    bool derecha = false;
		
		float tam = 2.0f; // ?? Aumentado desde 2.2
	    int ancho = obtenerAnchoVisual(ruta);
	    float xInicial = derecha ? -100.0f : ANCHO + 120.0f;
	
	    for (int i = 0; i < 2; ++i) {
	        float x = derecha
	            ? xInicial + i * (ancho + separacion)
	            : xInicial - i * (ancho + separacion);
	        autos.emplace_back(x, y, velocidad, derecha, ruta, tam);
	    }
	}
    
    // ==================== TORTUGAS ====================

	// Spawner genérico (con auto-ajuste) — úsalo para FILA 11
	auto spawnTortugasFila = [&](float yFila, bool derecha, float pixel, float vel,
	                             int grupos, int nPorGrupo, int grupoConAnim,
	                             float gapDentro, float gapGrupos)
	{
	    Tortuga molde(0, yFila, pixel, derecha, vel);
	    const float span = std::max(1.0f, molde.GetLargoMovimientoPx()); // largo real por la rotación
	
	    const float margin    = 30.0f;                         // margen interior
	    const float available = ANCHO - 2.0f * margin;         // ancho útil visible
	
	    // Ancho base de un grupo (n tortugas)
	    float groupW = nPorGrupo * span + (nPorGrupo - 1) * gapDentro;
	
	    // Si 4 grupos no caben, ajustamos separaciones (entre grupos y, si hace falta, dentro del grupo)
	    float totalW = grupos * groupW + (grupos - 1) * gapGrupos;
	    if (totalW > available) {
	        // reajusta separación entre grupos
	        gapGrupos = std::max(6.0f, (available - grupos * groupW) / std::max(1, grupos - 1));
	        totalW = grupos * groupW + (grupos - 1) * gapGrupos;
	
	        // si aún no cabe, reduce separación dentro del grupo
	        if (totalW > available) {
	            gapDentro = std::max(6.0f, (available - grupos * nPorGrupo * span - (grupos - 1) * gapGrupos)
	                                          / (grupos * std::max(1, nPorGrupo - 1)));
	            groupW = nPorGrupo * span + (nPorGrupo - 1) * gapDentro;
	            totalW = grupos * groupW + (grupos - 1) * gapGrupos;
	        }
	    }
	
	    // punto de inicio para colocar TODOS los grupos dentro del ancho visible
	    const float start = derecha ? margin : (ANCHO - margin - totalW);
	
	    for (int g = 0; g < grupos; ++g) {
	        const float xGroupStart = start + g * (groupW + gapGrupos);
	
	        for (int i = 0; i < nPorGrupo; ++i) {
	            float x;
	            if (derecha) {
	                x = xGroupStart + i * (span + gapDentro);
	            } else {
	                const int idx = (nPorGrupo - 1) - i; // líder adelante hacia la izquierda
	                x = xGroupStart + idx * (span + gapDentro);
	            }
	
	            tortugas.emplace_back(x, yFila, pixel, derecha, vel);
	            if (g == grupoConAnim) tortugas.back().SetAnimActiva(true);
	        }
	    }
	};
	
	// Spawner SIN auto-ajuste (respeta EXACTAMENTE los gaps) — úsalo para FILA 8
		auto spawnTortugasFilaFixed = [&](float yFila, bool derecha, float pixel, float vel,
	                                  int grupos, int nPorGrupo, int grupoConAnim,
	                                  float gapDentro, float gapGrupos)
		{
	    Tortuga molde(0, yFila, pixel, derecha, vel);
	    const float span   = std::max(1.0f, molde.GetLargoMovimientoPx()); // largo real (filas*pixel)
	    const float margin = 30.0f;
	    const float eps    = 0.5f; // evita cortes por redondeo
	
	    const float groupW = nPorGrupo * span + (nPorGrupo - 1) * gapDentro;
	    const float totalW = grupos * groupW + (grupos - 1) * gapGrupos;
	
	    for (int g = 0; g < grupos; ++g) {
	        float xGroupStart;
	
	        if (derecha) {
	            // De IZQ -> DER: anclar por el borde izquierdo
	            const float startLeft = margin + eps;
	            xGroupStart = startLeft + g * (groupW + gapGrupos);
	        } else {
	            // De DER -> IZQ: anclar por el borde derecho (¡fix del primer trío!)
	            const float rightEdgeGroup = (ANCHO - margin - eps) - g * (groupW + gapGrupos);
	            xGroupStart = rightEdgeGroup - groupW;
	        }
	
	        for (int i = 0; i < nPorGrupo; ++i) {
	            float x;
	            if (derecha) {
	                // dentro del grupo: normal
	                x = xGroupStart + i * (span + gapDentro);
	            } else {
	                // dentro del grupo hacia la izquierda: líder pegado al borde derecho del grupo
	                const float rightEdge = xGroupStart + groupW - span;
	                x = rightEdge - i * (span + gapDentro);
	            }
	
	            tortugas.emplace_back(x, yFila, pixel, derecha, vel);
	            if (g == grupoConAnim) tortugas.back().SetAnimActiva(true);
	        }
	    }
	};

	
	// ---------- Llamadas específicas ----------
	
	// FILA 11: 4 grupos de 2 (primer grupo con animación) — usa spawner con auto-ajuste
	spawnTortugasFila(ALTURA_ZONA * 11 - 7.5f, false,  2.3f, 2.2f,
	                  4, 2, 0, -2.0f, 260.0f);
	
	// FILA 8: 4 grupos de 3 (último grupo con animación) — usa spawner FIXED (sin auto-ajuste)
	spawnTortugasFilaFixed(ALTURA_ZONA * 8 - 6.0f, false, 2.3f, 2.2f,
	                       4, 3, 0, -2.0f, 65.0f);
	
	// ================== FIN TORTUGAS ==================


	
	// === TRONCOS PERSONALIZADOS ===

	// Fila 9 - Troncos pequeños (5), de izquierda a derecha con separacion uniforme
	{
	    std::string ruta = "Tronco_Pequeño.txt";
	    float y = ALTURA_ZONA * 9 + 48;
	    float pixelSize = 2.9f;
	    float velocidad = 2.5f;
	
	    int ancho = obtenerAnchoVisual(ruta);
	    float separacion = ancho * pixelSize - 160; // Ajusta este valor para la separación uniforme
	
	    for (int i = 0; i < 5; ++i) { // Cambiado a 5 troncos
	        float x = i * separacion;
	        troncos.emplace_back(x, y, velocidad, true, ruta, pixelSize);
	    }
	}
	
	//-----------------------------------------------------
	
	// Fila 10 - Troncos grandes (3), de izquierda a derecha con la primera separacion mayor
	{
	    std::string ruta = "Tronco_Grande.txt";
	    float y = ALTURA_ZONA * 10 + 48;
	    float pixelSize = 2.9f;
	    float velocidad = 4.0f;
	
	    int ancho = obtenerAnchoVisual(ruta);
	    float anchoReal = ancho * pixelSize; // Ancho visual del sprite
	    
	    // Separación entre el primer y segundo tronco
	    float separacion1y2 = -350.0f; // Ajusta este valor para la separación mayor
	    
	    // Separación entre el segundo y tercer tronco
	    float separacion2y3 = 100.0f; // Ajusta este valor para la separación normal
	    
	    float x0 = 300.0f;
	    float x1 = x0 + anchoReal + separacion1y2; // Posición del segundo tronco
	    float x2 = x1 + anchoReal + separacion2y3; // Posición del tercer tronco
	
	    troncos.emplace_back(x0, y, velocidad, true, ruta, pixelSize);
	    troncos.emplace_back(x1, y, velocidad, true, ruta, pixelSize);
	    troncos.emplace_back(x2, y, velocidad, true, ruta, pixelSize);
	}
	
	//-----------------------------------------------------
	
	// Fila 12 - Troncos medianos (4), de izquierda a derecha con separacion uniforme
	{
	    std::string ruta = "Tronco_Mediano.txt"; // Asegúrate de que esta línea esté correcta
	    float y = ALTURA_ZONA * 12 + 48;
	    float pixelSize = 2.9f;
	    float velocidad = 3.2f;
	
	    int ancho = obtenerAnchoVisual(ruta); // Obtiene el ancho del tronco mediano
	    float separacion = ancho * pixelSize - 280; // Ajusta este valor para la separación entre los 4 troncos
	
	    for (int i = 0; i < 4; ++i) { // Este bucle asegura que se creen exactamente 4 troncos
	        float x = i * separacion;
	        troncos.emplace_back(x, y, velocidad, true, ruta, pixelSize);
	    }
	}


}

void MotorJuego::ScaleSpeeds(float factor) {
    for (auto& a : autos)      a.SetVelocidad(a.GetVelocidad() * factor);
    for (auto& tr : troncos)   tr.ScaleVelocidad(factor);
    for (auto& tg : tortugas)  tg.SetVelocidad(tg.GetVelocidad() * factor);
}


void MotorJuego::Actualizar() {
    for (int i = 0; i < autos.size(); i++) {
        autos[i].Actualizar();
    }
    for (int i = 0; i < troncos.size(); i++) {
        troncos[i].Actualizar();
    }
    for (Tortuga &t : tortugas) {
    t.Actualizar();
	}

}

void MotorJuego::Dibujar() {
    for (int i = 0; i < autos.size(); i++) {
        autos[i].Dibujar();
    }
    for (int i = 0; i < troncos.size(); i++) {
        troncos[i].Dibujar();
    }
    for (int i = 0; i < ranasFijas.size(); i++) {
        ranasFijas[i].Dibujar();
    }
    for (Tortuga& t : tortugas) {
    t.Dibujar();
	}
}

std::vector<Auto>& MotorJuego::GetAutos() {
    return autos;
}

std::vector<Tronco>& MotorJuego::GetTroncos() {
    return troncos;
}

bool MotorJuego::CuevaEstaOcupada(int index) const {
    if (index < 0 || index >= 6) return true;
    return cuevasOcupadas[index];
}

void MotorJuego::OcuparCueva(int index) {
    if (index >= 0 && index < 6) {
        cuevasOcupadas[index] = true;

        float espacio = ANCHO / 6.0f;
        float margenX = espacio * 0.20f;
        float anchoCueva = espacio * 0.6f;
        float altoCueva = ALTURA_ZONA * 0.9f;

        float xInicioCueva = index * espacio + margenX;

        float tam = 2.2f;
        float iconoAncho = 15 * tam;
        float iconoAlto = 11 * tam;

        float xRana = xInicioCueva + (anchoCueva - iconoAncho) / 3.0f;
        float yRana = ALTURA_ZONA * 13 + (altoCueva - iconoAlto) / 1.2f;

        AgregarRanaFija(xRana, yRana);
    }
}

bool MotorJuego::TodasCuevasLlenas() const {
    for (int i = 0; i < 6; ++i) {
        if (!cuevasOcupadas[i]) return false;
    }
    return true;
}

void MotorJuego::ResetCuevas() {
    for (int i = 0; i < 6; ++i) {
        cuevasOcupadas[i] = false;
    }
    ranasFijas.clear();
}

void MotorJuego::AgregarRanaFija(float x, float y) {
    ranasFijas.push_back(RanaCuevita(x, y, 2.2f));
}

const std::vector<RanaCuevita>& MotorJuego::GetRanasFijas() const {
    return ranasFijas;
}

