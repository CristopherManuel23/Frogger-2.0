#pragma once
#include <string>

// Forward declaration: NO exponemos los headers de SDL en el .h público
struct Mix_Chunk;

namespace Audio {
    // ========= Ciclo de vida del audio =========
    bool init();
    void quit();

    // ========= Carga de recursos =========
    // Agregamos la ruta del sfx de choque al final
    bool cargarRecursos(const std::string& rutaMusicaMenu,
                        const std::string& rutaSfxSalto,
                        const std::string& rutaSfx20s,
                        const std::string& rutaSfxNivelOK,
                        const std::string& rutaSfxGameOver,
                        const std::string& rutaSfxChoque);  // <<< NUEVO

    // ========= Música de menú =========
    void playMenuMusic(bool ensurePlaying = true, int loops = -1, int volume = 64);
    void stopMenuMusic(int fadeMs = 0);

    // ========= Eventos de juego =========
    void onTiempoRestante(int segundos);
    void resetRondaFlags();
    void playSfxLevelWin();
    void playSfxGameOver();

    // <<< NUEVO: SFX de choque >>>
    void playSfxChoque(int volume = -1);

    // ========= Utilidades de SFX =========
    Mix_Chunk* cargarSFX(const std::string& ruta);
    void playSFX(Mix_Chunk* sfx, int loops = 0, int channel = -1, int volume = -1);

    // ========= SFX globales expuestos =========
    extern Mix_Chunk* SFX_Salto; // salto de la rana (usado desde el main)
}

