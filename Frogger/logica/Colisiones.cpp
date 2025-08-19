#include "Colisiones.h"
#include <cmath>
#include <fstream>
#include <algorithm> // std::max
#include <string>
#include <GL/freeglut.h>
#include <unordered_map>
#include <ctime>

	// -------- Colisión con autos ----------
	bool Colisiones::ColisionConAuto(float ranaX, float ranaY, const std::vector<Auto>& autos) {
	    float ranaW = 15.0f * 2.2f;  // ojo: si tu rana se dibuja a 4.0f, puedes unificar esto luego
	    float ranaH = 11.0f * 2.2f;
	
	    for (const Auto& autoObj : autos) {
	        float x = autoObj.GetX();
	        float y = autoObj.GetY();
	        std::string ruta = autoObj.GetRutaSprite();
	        float pixelSize = autoObj.GetTamanioPixel();
	        bool direccionDerecha = autoObj.DireccionDerecha();
	
	        std::ifstream archivo(ruta.c_str());
	        if (!archivo.is_open()) continue;
	
	        int ancho = 0, alto = 0;
	        std::string linea;
	        while (std::getline(archivo, linea)) {
	            if ((int)linea.length() > ancho) ancho = (int)linea.length();
	            alto++;
	        }
	        archivo.close();
	
	        float autoW = ancho * pixelSize;
	        float autoH = alto * pixelSize;
	
	        float offsetX, offsetY;
	        if (direccionDerecha) {
	            offsetX = -autoH * 1.1f; // ajustar colisiones autos
	            offsetY =  autoW * 0.30f;
	        } else {
	            offsetX =  autoH * 0.40f;
	            offsetY = -autoW * 0.15f;
	        }
	
	        float boxX = x + offsetX;
	        float boxY = y + offsetY;
	        float boxW = autoH * 1.1f;
	        float boxH = autoW * 1.1f;
	
	        float centroRanaX = ranaX + ranaW / 4.0f;
	        float centroRanaY = ranaY + ranaH / 4.0f;
	
	        if (centroRanaX >= boxX && centroRanaX <= boxX + boxW &&
	            centroRanaY >= boxY && centroRanaY <= boxY + boxH) {
	            return true;
	        }
	    }
	
	    return false;
	}

	// -------- Colisión con troncos ----------
	bool Colisiones::EstaSobreTronco(float& ranaX, float ranaY, const std::vector<Tronco>& troncos)
	{
	    // Footbox de la rana
	    const float ranaPixel = 4.0f;
	    const float ranaW = 15.0f * ranaPixel;
	    const float ranaH = 11.0f * ranaPixel;
	
	    const float footW = ranaW * 0.50f;
	    const float footH = std::max(8.0f, ranaH * 0.18f);
	    const float footL = ranaX + (ranaW - footW) * 0.5f;
	    const float footR = footL + footW;
	    const float footB = ranaY;
	    const float footT = ranaY + footH;
	
	    for (const Tronco& tr : troncos)
	    {
	        // === medir sprite del tronco ===
	        const std::string ruta = tr.GetRutaSprite();
	        const float px = tr.GetTamanioPixel();
	
	        int colsMax = 0, rows = 0;
	        std::ifstream f(ruta.c_str());
	        if (f.is_open()) {
	            std::string linea;
	            while (std::getline(f, linea)) { colsMax = std::max(colsMax, (int)linea.length()); rows++; }
	            f.close();
	        }
	        if (!colsMax || !rows) continue;
	
	        const float ancho = colsMax * px;
	        const float alto  = rows    * px;
	
	        // AABB base
	        const float baseL = tr.GetX();
	        const float baseR = tr.GetX() + ancho;
	        const float baseT = tr.GetY();
	
	        // === banda pisable ===
	        const float padX = -12.0f; // <-- Aumenta este valor para reducir el ancho de la colisión
	        const float padY = 12.0f;
	        float       offsetDown = 11.0f;
	
	        float surfaceBand = std::max(12.0f, alto * 0.35f);
	        if (ruta.find("Grande") != std::string::npos || ruta.find("GRANDE") != std::string::npos) {
	            surfaceBand = std::max(14.0f, alto * 0.42f);
	            offsetDown  = 8.0f;
	        }
	
	        const float bandTop    = baseT - offsetDown + padY;
	        const float bandBottom = bandTop - surfaceBand - 2.0f * padY;
	        const float bandLeft   = baseL - padX;
	        const float bandRight  = baseR + padX;
	
	        // overlap footbox vs banda
	        const bool overlap =
	            (footL < bandRight) && (footR > bandLeft) &&
	            (footB < bandTop)   && (footT > bandBottom);
	
	        if (!overlap) continue;
	        
	        // Mover la rana con el tronco
	        float velocidadTronco = tr.GetVelocidad();
	        if (!tr.DireccionDerecha()) {
	            velocidadTronco = -velocidadTronco;
	        }
	
	        ranaX += velocidadTronco;
	        
	        return true;
	    }
	    
	    return false;
	}



	// Colisiones Tortugas
	bool Colisiones::EstaSobreTortuga(float& ranaX, float ranaY,
	                                  const std::vector<Tortuga>& tortugas,
	                                  bool& hundida)
	{
	    hundida = false;
	
	    // --- Footbox de la rana ---
	    const float ranaPixel = 4.0f;
	    const float ranaW = 15.0f * ranaPixel;
	    const float ranaH = 11.0f * ranaPixel;
	    const float footW = ranaW * 0.50f;
	    const float footH = std::max(8.0f, ranaH * 0.18f);
	    const float footL = ranaX + (ranaW - footW) * 0.5f;
	    const float footR = footL + footW;
	    const float footB = ranaY;
	    const float footT = ranaY + footH;
	    
	    for (const Tortuga& t : tortugas)
	    {
	        // ===== medir sprite y construir tu banda =====
	        const std::string ruta = "Tortuga.txt";
	        const float px = t.GetPixelSize();
	        int colsMax = 0, rows = 0;
	        std::ifstream f(ruta.c_str());
	        if (f.is_open()) {
	            std::string linea;
	            while (std::getline(f, linea)) {
	                colsMax = std::max(colsMax, (int)linea.length());
	                rows++;
	            }
	            f.close();
	        }
	        if (!colsMax || !rows) continue;
	
	        const float ancho = colsMax * px;
	        const float alto  = rows    * px;
	        const float baseOffsetX = 70.0f;
	        const float baseOffsetY = 78.0f;
	        const float baseExpandX = -11.0f;
	        const float baseExpandY = -15.0f;
	        float baseL = t.GetX() + baseOffsetX - baseExpandX;
	        float baseR = t.GetX() + ancho       + baseOffsetX + baseExpandX;
	        float baseT = t.GetY() + baseOffsetY + baseExpandY;
	        float baseB = t.GetY() - alto        + baseOffsetY - baseExpandY;
	        const float bandShiftX  = 0.0f;
	        const float padLeft     = 4.0f;
	        const float padRight    = 4.0f;
	        const float padY        = 13.5f;
	        float       offsetDown  = 13.0f;
	        float       surfaceBandFactor = 0.32f;
	        float surfaceBand = std::max(10.0f, alto * surfaceBandFactor);
	        const float bandTop    = baseT - offsetDown + padY;
	        const float bandBottom = bandTop - surfaceBand - 2.0f * padY;
	        float L = baseL - padLeft  + bandShiftX;
	        float R = baseR + padRight + bandShiftX;
	        float T = bandTop;
	        float B = bandBottom;
	
	        // Overlap footbox vs banda
	        const bool overlap =
	            (footL < R) && (footR > L) &&
	            (footB < T) && (footT > B);
	
	        if (!overlap) continue;
	        
	        // Si la tortuga no es pisable, la rana se hunde inmediatamente
	        if (!t.EsPisable()) {
	            hundida = true;
	            return true;
	        }
	
	        // Mover la rana con la tortuga
	        float velocidadTortuga = t.GetVelocidad();
	        if (!t.VaHaciaLaDerecha()) {
	            velocidadTortuga = -velocidadTortuga;
	        }
	        
	        ranaX += velocidadTortuga;
	        
	        hundida = false;
	        return true;
	    }
	
	    return false;
	}
