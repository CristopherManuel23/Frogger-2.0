#include "Audio.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <cstdio>
#include <string>

namespace Audio {
    // Música
    static Mix_Music* sMusicaMenu = nullptr;

    // SFX
    Mix_Chunk* SFX_Salto    = nullptr;  // expuesto en el header
    static Mix_Chunk* SFX_20s      = nullptr;
    static Mix_Chunk* SFX_NivelOK  = nullptr;
    static Mix_Chunk* SFX_GameOver = nullptr;
    static Mix_Chunk* SFX_Choque   = nullptr; // <<< NUEVO

    // Estado
    static bool sAudioOK = false;
    static bool sAviso20sDisparado = false;
}

static void logSDLError(const char* tag, const char* err) {
    std::printf("[%s] %s\n", tag, err ? err : "(sin mensaje)");
}

bool Audio::init() {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        logSDLError("Audio", SDL_GetError());
        sAudioOK = false;
        return false;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) < 0) {
        logSDLError("Mix_OpenAudio", Mix_GetError());
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        sAudioOK = false;
        return false;
    }
    Mix_AllocateChannels(32);
    sAudioOK = true;
    return true;
}

void Audio::quit() {
    if (!sAudioOK) return;

    // Detener música
    if (Mix_PlayingMusic()) Mix_HaltMusic();

    // Liberar música
    if (sMusicaMenu) { Mix_FreeMusic(sMusicaMenu); sMusicaMenu = nullptr; }

    // Liberar SFX
    if (SFX_Salto)      { Mix_FreeChunk(SFX_Salto);      SFX_Salto = nullptr; }
    if (SFX_20s)        { Mix_FreeChunk(SFX_20s);        SFX_20s = nullptr; }
    if (SFX_NivelOK)    { Mix_FreeChunk(SFX_NivelOK);    SFX_NivelOK = nullptr; }
    if (SFX_GameOver)   { Mix_FreeChunk(SFX_GameOver);   SFX_GameOver = nullptr; }
    if (SFX_Choque)     { Mix_FreeChunk(SFX_Choque);     SFX_Choque = nullptr; } // <<< NUEVO

    Mix_CloseAudio();
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    sAudioOK = false;
}

static Mix_Music* cargarMUS(const std::string& ruta) {
    Mix_Music* m = Mix_LoadMUS(ruta.c_str());
    if (!m) {
        std::printf("[Audio] No pude cargar música '%s': %s\n", ruta.c_str(), Mix_GetError());
    }
    return m;
}

Mix_Chunk* Audio::cargarSFX(const std::string& ruta) {
    Mix_Chunk* s = Mix_LoadWAV(ruta.c_str());
    if (!s) {
        std::printf("[Audio] No pude cargar SFX '%s': %s\n", ruta.c_str(), Mix_GetError());
    }
    return s;
}

// <<< Firma extendida: añadimos rutaSfxChoque >>>
bool Audio::cargarRecursos(const std::string& rutaMusicaMenu,
                           const std::string& rutaSfxSalto,
                           const std::string& rutaSfx20s,
                           const std::string& rutaSfxNivelOK,
                           const std::string& rutaSfxGameOver,
                           const std::string& rutaSfxChoque) // <<< NUEVO
{
    if (!sAudioOK) {
        std::printf("[Audio] cargarRecursos llamado sin init()\n");
        return false;
    }

    // Música de menú
    sMusicaMenu = cargarMUS(rutaMusicaMenu);

    // SFX
    if (!SFX_Salto && !rutaSfxSalto.empty())
        SFX_Salto = cargarSFX(rutaSfxSalto);

    if (!SFX_20s && !rutaSfx20s.empty())
        SFX_20s = cargarSFX(rutaSfx20s);

    if (!SFX_NivelOK && !rutaSfxNivelOK.empty())
        SFX_NivelOK = cargarSFX(rutaSfxNivelOK);

    if (!SFX_GameOver && !rutaSfxGameOver.empty())
        SFX_GameOver = cargarSFX(rutaSfxGameOver);

    if (!SFX_Choque && !rutaSfxChoque.empty())
        SFX_Choque = cargarSFX(rutaSfxChoque);  // <<< NUEVO

    bool okMinimos = (sMusicaMenu != nullptr);
    return okMinimos;
}

void Audio::playMenuMusic(bool ensurePlaying, int loops, int volume) {
    if (!sAudioOK || !sMusicaMenu) return;

    Mix_VolumeMusic(volume); // 0..128
    if (ensurePlaying) {
        if (!Mix_PlayingMusic()) {
            if (Mix_PlayMusic(sMusicaMenu, loops) < 0) {
                logSDLError("PlayMusic", Mix_GetError());
            }
        }
    } else {
        if (Mix_PlayMusic(sMusicaMenu, loops) < 0) {
            logSDLError("PlayMusic", Mix_GetError());
        }
    }
}

void Audio::stopMenuMusic(int fadeMs) {
    if (!sAudioOK) return;
    if (!Mix_PlayingMusic()) return;
    if (fadeMs > 0) {
        if (Mix_FadeOutMusic(fadeMs) == 0) {
            Mix_HaltMusic();
        }
    } else {
        Mix_HaltMusic();
    }
}

void Audio::onTiempoRestante(int segundos) {
    if (!sAudioOK) return;
    if (segundos <= 20 && !sAviso20sDisparado) {
        sAviso20sDisparado = true;
        if (SFX_20s) Mix_PlayChannel(-1, SFX_20s, 0);
    }
}

void Audio::resetRondaFlags() {
    sAviso20sDisparado = false;
}

void Audio::playSfxLevelWin() {
    if (!sAudioOK) return;
    if (SFX_NivelOK) Mix_PlayChannel(-1, SFX_NivelOK, 0);
}

void Audio::playSfxGameOver() {
    if (!sAudioOK) return;
    if (SFX_GameOver) Mix_PlayChannel(-1, SFX_GameOver, 0);
}

// <<< NUEVO: reproducción del SFX de choque >>>
void Audio::playSfxChoque(int volume) {
    if (!sAudioOK || !SFX_Choque) return;
    if (volume >= 0) Mix_VolumeChunk(SFX_Choque, volume); // 0..128
    Mix_PlayChannel(-1, SFX_Choque, 0);
}

void Audio::playSFX(Mix_Chunk* sfx, int loops, int channel, int volume) {
    if (!sAudioOK || !sfx) return;
    if (volume >= 0) Mix_VolumeChunk(sfx, volume); // 0..128
    Mix_PlayChannel(channel, sfx, loops);
}

