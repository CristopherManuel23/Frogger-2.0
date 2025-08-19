#include <GL/glut.h>
#include <string>
#include "../Vista/Renderizador.h"
#include "../Utilidades/Constantes.h"
#include "../Nucleo/Rana.h"
#include "../Logica/MotorJuego.h"
#include "../Logica/Colisiones.h"
#include "../Nucleo/HUD.h"
#include <sstream>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>

// ==== NUEVO: SDL2 / SDL2_mixer para audio ====
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

// ==== NUEVO: módulo de audio centralizado ====
#include "../Nucleo/Audio.h"

// ==== NUEVO: efecto de choque (parpadeo 3s) ====
#include "../Nucleo/EfectoChoque.h"

// ======= Objetos globales =======
Renderizador render;
Rana rana;
MotorJuego motor;
HUD hud;
// ==== NUEVO: instancia del efecto de choque ====
EfectoChoque gEfectoChoque;

// ======= Estados de UI / Juego =======
enum class UiState { MENU, INSTRUCTIONS, GAME };
UiState uiState = UiState::MENU;

enum class MenuFade { Idle, FadingOutToGame, GameFadingIn };
MenuFade menuFade = MenuFade::Idle;

enum class GameState {
    Playing,
    FadingOutLevelUp,
    FadingOutGameOver,
    HoldGameOver,
    FadingIn,
    // ==== NUEVO: mantener el efecto de choque en pantalla antes del respawn ====
    HoldDeathEffect
};
GameState gState = GameState::Playing;

float fadeAlpha = 0.0f;
const float FADE_SPEED = 1.5f;
const float GAMEOVER_HOLD = 2.0f;
float holdTimer = 0.0f;

// ======= PAUSA (sólo mouse) =======
bool  gPaused = false;      // ¿estamos en el menú de pausa?
int   gPauseIndex = -1;     // índice hover (–1 = ninguno)

// ---- Ajustes visuales del panel de pausa ----
static float PAUSE_PANEL_W = 480.0f;   // ancho del panel
static float PAUSE_PANEL_H = 300.0f;   // alto del panel
static float PAUSE_PANEL_Y = 0.52f;    // centro vertical relativo (0..1)
static float PAUSE_ALPHA   = 0.84f;    // transparencia (0=transp,1=opaco)
static float PAUSE_TITLE_SCALE = 0.26f;
static float PAUSE_MENU_SCALE  = 0.19f;
static float PAUSE_HINT_SCALE  = 0.14f;
static float PAUSE_LINE_H      = 34.0f;   // interlineado de opciones
static float PAUSE_FIRST_YOFF  = 96.0f;   // distancia desde arriba hasta 1ª opción

// ---- Offsets para ALINEAR MANUALMENTE cada texto de PAUSA ----
// Título:
static float PAUSE_TITLE_OFFSET_X = -40.0f;  // << MUEVE el TÍTULO en X
static float PAUSE_TITLE_OFFSET_Y = 0.0f;    // << MUEVE el TÍTULO en Y (positivo = arriba)

// Opciones (índices):
// 0 = "Reanudar", 1 = "Reiniciar Nivel", 2 = "Volver al Menu", 3 = "Salir"
static float PAUSE_ITEM_OFFSET_X[4] = {
    -170.0f,   // << MUEVE en X la opción (0) Reanudar
    -160.0f,   // << MUEVE en X la opción (1) Reiniciar Nivel
    -160.0f,   // << MUEVE en X la opción (2) Volver al Menu
    -170.0f    // << MUEVE en X la opción (3) Salir
};
static float PAUSE_ITEM_OFFSET_Y[4] = {
    -25.0f,    // << MUEVE en Y la opción (0) Reanudar
    -25.0f,    // << MUEVE en Y la opción (1) Reiniciar Nivel
    -25.0f,    // << MUEVE en Y la opción (2) Volver al Menu
    -25.0f     // << MUEVE en Y la opción (3) Salir
};

// Hint inferior:
static float PAUSE_HINT_OFFSET_X = -150.0f;  // << MUEVE el HINT en X
static float PAUSE_HINT_OFFSET_Y = 0.0f;     // << MUEVE el HINT en Y

// Para delta time
int lastTimeMs = 0;

// ======= Datos del Menú =======
struct Rect { float x, y, w, h; };
std::vector<Rect> menuItems;   // botones del menú principal
int menuHover = -1;

// Back del submenú Instructions
Rect instrBackRect{0,0,0,0};
bool instrHover = false;

// Rects clicables del menú de PAUSA (mouse)
std::vector<Rect> pauseItemRects;

// ======= Viewport (mouse -> coords del juego) =======
static int gVPX = 0, gVPY = 0, gVPW = ANCHO, gVPH = ALTO;

// ==================== AJUSTES FINOS (TÚ LOS MODIFICAS) ====================
// A) MENÚ PRINCIPAL: offsets individuales de texto por botón (0=Play,1=Instr,2=Quit)
static float BTN_TX_OFFSET_X[3] = {
    -50.0f,   // mover "Play Game" en X
    -48.0f,   // mover "Instructions" en X
    -50.0f    // mover "Quit Game" en X
};
static float BTN_TX_OFFSET_Y[3] = {
    -15.0f,   // mover "Play Game" en Y
    -15.0f,   // mover "Instructions" en Y
    -15.0f    // mover "Quit Game" en Y
};

// ==== AJUSTES DEL EFECTO DE CHOQUE ====
// Sube/baja el tamaño (1.0 = igual). (Si agregamos SetEscala en EfectoChoque lo usarás aquí)
static float CHOQUE_ESCALA   = 3.0f;   // << TAMAÑO del sprite de choque
// Mueve el sprite de choque respecto al punto donde mueres:
static float CHOQUE_OFFSET_X = 0.0f;    // << COORDENADA X: pon + o - para mover
static float CHOQUE_OFFSET_Y = 50.0f;    // << COORDENADA Y: pon + o - para mover

// B) INSTRUCCIONES (panel y textos)
static float INSTR_PANEL_W_PCT = 0.80f;
static float INSTR_PANEL_H_PCT = 0.55f;
static float INSTR_PANEL_Y_BIAS = 0.55f;

// Título “INSTRUCCIONES”
static float INSTR_TITLE_OFFSET_X = 200.0f; // mover TÍTULO en X
static float INSTR_TITLE_OFFSET_Y = 35.0f;  // mover TÍTULO en Y (desde arriba)
static float INSTR_TITLE_SCALE    = 0.28f;  // tamaño

// Párrafo
static float INSTR_TEXT_START_X   = 24.0f;  // mover PÁRRAFO en X
static float INSTR_TEXT_START_Y   = 100.0f; // mover PÁRRAFO en Y (desde arriba)
static float INSTR_TEXT_LINE_H    = 26.0f;  // interlineado
static float INSTR_TEXT_SCALE     = 0.18f;  // tamaño texto

// Botón “Volver”: offsets del texto
static float BACK_TX_OFFSET_X     = -22.0f; // mover texto VOLVER en X
static float BACK_TX_OFFSET_Y     = -14.0f; // mover texto VOLVER en Y

// ================= Utilidades =================
static bool LeerLinea(std::istream& in, std::string& linea) {
    if (!std::getline(in, linea)) return false;
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
    return true;
}

void centrarRana() {
    float inicioX = (ANCHO - 15 * 4.0f) / 2;
    float inicioY = ALTURA_ZONA * 1 + 5;
    rana.SetPosicion(inicioX, inicioY);
}

// Dibuja sprite ASCII desde archivo (paleta simple por letras)
static void drawSpriteTXT(const std::string& ruta, float x, float y, float escala) {
    std::ifstream f(ruta.c_str());
    if (!f.is_open()) return;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(escala, escala, 1.0f);

    std::string linea; int fila = 0;
    while (LeerLinea(f, linea)) {
        for (int col = 0; col < (int)linea.size(); ++col) {
            char c = linea[col];
            switch (c) {
                case 'L': glColor3f(0.64f, 0.86f, 0.33f); break;
                case 'D': glColor3f(0.08f, 0.20f, 0.05f); break;
                case 'R': glColor3f(0.95f, 0.20f, 0.20f); break;
                case 'N': glColor3f(1.0f, 1.0f, 1.0f); break;
                case 'W': glColor3f(0.95f, 0.95f, 0.95f); break;
                case 'V': glColor3f(0.0f, 0.5f, 0.0f); break;
                case '_': continue;
                default : glColor3f(0,0,0); break;
            }
            glBegin(GL_QUADS);
                glVertex2f((float)col,     (float)-fila);
                glVertex2f((float)col + 1, (float)-fila);
                glVertex2f((float)col + 1, (float)-fila - 1);
                glVertex2f((float)col,     (float)-fila - 1);
            glEnd();
        }
        ++fila;
    }
    glPopMatrix();
    f.close();
}

// Fade overlay
static void drawFadeOverlay(float alpha) {
    if (alpha <= 0.0f) return;
    if (alpha > 1.0f) alpha = 1.0f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.f, 0.f, 0.f, alpha);
    glBegin(GL_QUADS);
        glVertex2f(0,0); glVertex2f(ANCHO,0);
        glVertex2f(ANCHO,ALTO); glVertex2f(0,ALTO);
    glEnd();
    glDisable(GL_BLEND);
}

// Acciones estándar
static void performLevelUp() {
    // <<< AUDIO: sfx al pasar de nivel >>>
    Audio::playSfxLevelWin();

    motor.ScaleSpeeds(1.10f);
    motor.ResetCuevas();
    hud.ReiniciarTiempo();
    hud.SetScore(hud.GetScore() + 200);
    hud.IncrementarNivel();
    rana = Rana();
    centrarRana();

    // <<< AUDIO: permite que el aviso de 20s vuelva a sonar en la nueva ronda >>>
    Audio::resetRondaFlags();
}

static void performGameOverReset() {
    hud.ReiniciarVidas();
    hud.ReiniciarTiempo();
    hud.SetScore(0);
    hud.SetNivel(1);
    motor = MotorJuego();
    centrarRana();

    // <<< AUDIO: rearmar aviso de 20s al reiniciar todo >>>
    Audio::resetRondaFlags();
}

// Reiniciar NIVEL ACTUAL completamente (vidas completas + score=0 + tiempo)
// Mantiene el número de nivel y re-aplica la escala de velocidad según el nivel.
static void restartLevelFull() {
    int nivelActual = 1;
#ifdef __GNUG__
    // nada especial para g++
#endif
    // Intento de acceder por método (si existe); si no, comenta esta línea:
    try { nivelActual = hud.GetNivel(); } catch(...) { nivelActual = 1; }

    motor = MotorJuego();         // reset entidades
    motor.ResetCuevas();          // cuevas vacías

    // re-aplica el scaling de velocidad del nivel actual (nivel 1 = sin escala)
    for (int i = 1; i < nivelActual; ++i) motor.ScaleSpeeds(1.10f);

    hud.ReiniciarVidas();         // vidas completas
    hud.ReiniciarTiempo();        // tiempo lleno
    hud.ResetearFilaAvance();
    hud.SetScore(0);              // score = 0
    // nivel permanece igual (no lo tocamos)
    centrarRana();

    // <<< AUDIO: rearmar aviso de 20s para esta ronda >>>
    Audio::resetRondaFlags();
}

// ======= Helpers de texto =======
static inline float StrokeWidth(const std::string& s, float escala) {
    return 13.0f * escala * (float)s.size();
}

// ================= Menú principal =================
void RenderMenu()
{
    // Fondo degradado
    glBegin(GL_QUADS);
        glColor3f(0.0f, 0.05f, 0.2f);
        glVertex2f(0, ALTO);
        glVertex2f(ANCHO, ALTO);
        glColor3f(0.0f, 0.0f, 0.0f);
        glVertex2f(ANCHO, 0);
        glVertex2f(0, 0);
    glEnd();

    // Sprite del título
    int cols = 0, rows = 0;
    {
        std::ifstream mf("Menu.txt");
        std::string ln;
        while (std::getline(mf, ln)) {
            if (!ln.empty() && ln.back() == '\r') ln.pop_back();
            cols = std::max<int>(cols, (int)ln.size());
            rows++;
        }
    }
    float escalaTitulo = 4.0f;
    float tituloW = cols * escalaTitulo;
    float xTitulo = (ANCHO - tituloW) * 0.5f;
    float yTitulo = ALTO + 1.0f;
    drawSpriteTXT("Menu.txt", xTitulo, yTitulo, escalaTitulo);

    // Botones
    float btnW = 360.0f;
    float btnH = 50.0f;
    float spacing = 24.0f;
    float startY = ALTO * 0.45f;
    float centerX = ANCHO * 0.5f;

    const char* opciones[] = { "Play Game", "Instructions", "Quit Game" };
    int numOpciones = (int)(sizeof(opciones) / sizeof(opciones[0]));

    menuItems.clear();
    for (int i = 0; i < numOpciones; i++) {
        float x = centerX - btnW * 0.5f;
        float y = startY - i * (btnH + spacing);
        menuItems.push_back({x, y, btnW, btnH});
    }

    for (int i = 0; i < numOpciones; i++) {
        const Rect& r = menuItems[i];
        if (i == menuHover) glColor3f(0.0f, 0.55f, 0.28f);
        else                glColor3f(0.0f, 0.40f, 0.20f);

        glBegin(GL_QUADS);
            glVertex2f(r.x, r.y);
            glVertex2f(r.x+r.w, r.y);
            glVertex2f(r.x+r.w, r.y+r.h);
            glVertex2f(r.x, r.y+r.h);
        glEnd();

        // --- TEXTO POR BOTÓN (ajuste individual con BTN_TX_OFFSET_X/Y) ---
        std::string t = opciones[i];
        float esc = 0.22f;
        float textW = StrokeWidth(t, esc);
        float tx = r.x + (r.w - textW) * 0.5f + BTN_TX_OFFSET_X[i];
        float ty = r.y + r.h * 0.5f + 6.0f + BTN_TX_OFFSET_Y[i];

        glColor3f(0.95f, 0.95f, 0.95f);
        hud.DibujarTextoEscalable(tx, ty, esc, t);
    }

    if (menuFade != MenuFade::Idle) drawFadeOverlay(fadeAlpha);
}

// ================= Submenú: Instrucciones =================
void RenderInstructions()
{
    glBegin(GL_QUADS);
        glColor3f(0.0f, 0.05f, 0.2f);
        glVertex2f(0, ALTO);
        glVertex2f(ANCHO, ALTO);
        glColor3f(0.0f, 0.0f, 0.0f);
        glVertex2f(ANCHO, 0);
        glVertex2f(0, 0);
    glEnd();

    float pw = ANCHO * INSTR_PANEL_W_PCT;
    float ph = ALTO  * INSTR_PANEL_H_PCT;
    float px = (ANCHO - pw) * 0.5f;
    float py = (ALTO  - ph) * INSTR_PANEL_Y_BIAS;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.20f, 0.12f, 0.85f);
    glBegin(GL_QUADS);
        glVertex2f(px,py); glVertex2f(px+pw,py);
        glVertex2f(px+pw,py+ph); glVertex2f(px,py+ph);
    glEnd();
    glDisable(GL_BLEND);

    glColor3f(0.95f, 0.95f, 0.95f);
    // Título (mover con INSTR_TITLE_OFFSET_X/Y)
    hud.DibujarTextoEscalable(px + INSTR_TITLE_OFFSET_X,
                              py + ph - INSTR_TITLE_OFFSET_Y,
                              INSTR_TITLE_SCALE,
                              "INSTRUCCIONES");

    // Párrafo (mover inicio con INSTR_TEXT_START_X/Y)
    float sx = px + INSTR_TEXT_START_X;
    float sy = py + ph - INSTR_TEXT_START_Y;
    float lineH = INSTR_TEXT_LINE_H;
    float esc  = INSTR_TEXT_SCALE;

    hud.DibujarTextoEscalable(sx, sy,                 esc, "- Moverse:  W  A  S  D");
    hud.DibujarTextoEscalable(sx, sy - 1*lineH,       esc, "- Evita los autos. Un golpe = pierdes 1 vida.");
    hud.DibujarTextoEscalable(sx, sy - 2*lineH,       esc, "- Cruza la carretera y usa troncos/tortugas.");
    hud.DibujarTextoEscalable(sx, sy - 3*lineH,       esc, "- Llena las 6 cuevas para pasar de nivel.");
    hud.DibujarTextoEscalable(sx, sy - 4*lineH,       esc, "- Vigila la barra de tiempo; no la dejes a cero.");

    // Botón Volver — hover igual al menú principal
    float bw = 160.0f, bh = 42.0f;
    float bx = px + pw - bw - 20.0f;
    float by = py + 20.0f;
    instrBackRect = { bx, by, bw, bh };

    if (instrHover) glColor3f(0.0f, 0.55f, 0.28f);
    else            glColor3f(0.0f, 0.40f, 0.20f);

    glBegin(GL_QUADS);
        glVertex2f(bx,by); glVertex2f(bx+bw,by);
        glVertex2f(bx+bw,by+bh); glVertex2f(bx,by+bh);
    glEnd();

    // Texto del botón Volver (offsets BACK_TX_OFFSET_X/Y)
    std::string txt = "Volver";
    float escB = 0.22f;
    float tW = StrokeWidth(txt, escB);
    float tx = bx + (bw - tW) * 0.5f + BACK_TX_OFFSET_X;
    float ty = by + bh * 0.5f + 6.0f   + BACK_TX_OFFSET_Y;
    glColor3f(0.95f,0.95f,0.95f);
    hud.DibujarTextoEscalable(tx, ty, escB, txt);
}

// ---- Conversión de coordenadas de ventana -> coords del juego
static bool windowToGameCoords(int winX, int winY, float& gx, float& gy) {
    int wy = glutGet(GLUT_WINDOW_HEIGHT) - winY;
    if (winX < gVPX || winX >= gVPX + gVPW ||
        wy   < gVPY || wy   >= gVPH + gVPY) return false;
    float nx = (winX - gVPX) / (float)gVPW;
    float ny = (wy   - gVPY) / (float)gVPH;
    gx = nx * ANCHO; gy = ny * ALTO; return true;
}

// ================= Mouse hover =================
static void onMouseMove(int x, int y) {
    float gx, gy;
    if (!windowToGameCoords(x, y, gx, gy)) {
        menuHover = -1; instrHover = false; gPauseIndex = -1;
        glutPostRedisplay(); return;
    }

    if (gPaused) {
        // Hover en PAUSA: resaltar opción
        gPauseIndex = -1;
        for (int i = 0; i < (int)pauseItemRects.size(); ++i) {
            const Rect& r = pauseItemRects[i];
            if (gx >= r.x && gx <= r.x + r.w && gy >= r.y && gy <= r.y + r.h) {
                gPauseIndex = i; break;
            }
        }
        glutPostRedisplay();
        return;
    }

    if (uiState == UiState::MENU) {
        menuHover = -1;
        for (int i = 0; i < (int)menuItems.size(); ++i) {
            const Rect& r = menuItems[i];
            if (gx >= r.x && gx <= r.x + r.w && gy >= r.y && gy <= r.y + r.h) { menuHover = i; break; }
        }
    } else if (uiState == UiState::INSTRUCTIONS) {
        instrHover = (gx >= instrBackRect.x && gx <= instrBackRect.x + instrBackRect.w &&
                      gy >= instrBackRect.y && gy <= instrBackRect.y + instrBackRect.h);
    }
    glutPostRedisplay();
}

// ================= Mouse click =================
static void onMouseClick(int button, int stateBtn, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || stateBtn != GLUT_DOWN) return;

    float gx, gy;
    if (!windowToGameCoords(x, y, gx, gy)) return;

    if (gPaused) {
        // Click en PAUSA (sólo mouse)
        for (int i = 0; i < (int)pauseItemRects.size(); ++i) {
            const Rect& r = pauseItemRects[i];
            if (gx >= r.x && gx <= r.x + r.w && gy >= r.y && gy <= r.y + r.h) {
                // 0 Reanudar, 1 Reiniciar Nivel (full), 2 Volver al Menu, 3 Salir
                if (i == 0) { gPaused = false; }
                else if (i == 1) { 
                    performGameOverReset();
                    uiState = UiState::GAME;
                    gPaused = false;
                    fadeAlpha = 0.0f;
                }
                else if (i == 2) { performGameOverReset(); uiState = UiState::MENU; gPaused = false; fadeAlpha = 0.0f; }
                else if (i == 3) { exit(0); }
                break;
            }
        }
        glutPostRedisplay();
        return;
    }

    if (uiState == UiState::MENU) {
        for (int i = 0; i < (int)menuItems.size(); ++i) {
            const Rect& r = menuItems[i];
            if (gx >= r.x && gx <= r.x + r.w && gy >= r.y && gy <= r.y + r.h) {
                if (i == 0) { menuFade = MenuFade::FadingOutToGame; }
                else if (i == 1) { uiState = UiState::INSTRUCTIONS; }
                else if (i == 2) { exit(0); }
                break;
            }
        }
    } else if (uiState == UiState::INSTRUCTIONS) {
        if (gx >= instrBackRect.x && gx <= instrBackRect.x + instrBackRect.w &&
            gy >= instrBackRect.y && gy <= instrBackRect.y + instrBackRect.h) {
            uiState = UiState::MENU;
        }
    }
}

// ================= Lógica base =================
void verificarEstadoJuego() {
    if (gState != GameState::Playing) return;
    if (gPaused) return; // en pausa no avanza nada

    // <<< CAMBIO MÍNIMO: capturar posición EXACTA al inicio del frame >>>
    float ranaX = rana.GetX();
    float ranaY = rana.GetY();

    hud.ActualizarTiempo();

    // <<< AUDIO: avisar una sola vez cuando el tiempo baja a 20s >>>
    Audio::onTiempoRestante(hud.GetTiempoRestante());

    if (motor.TodasCuevasLlenas()) { gState = GameState::FadingOutLevelUp; return; }

    // --- Tiempo agotado ---
    if (hud.TiempoAgotado()) {
        // registramos posición para el efecto
        const float dX = ranaX + CHOQUE_OFFSET_X;  // << AQUÍ MUEVES X DEL SPRITE DE CHOQUE
        const float dY = ranaY + CHOQUE_OFFSET_Y;  // << AQUÍ MUEVES Y DEL SPRITE DE CHOQUE

        hud.PerderVida();
        hud.ResetearFilaAvance();
        // <<< AUDIO: nueva vida/nueva ronda => rearmar aviso 20s >>>
        Audio::resetRondaFlags();

        // <<< AUDIO: choque >>>
        Audio::playSfxChoque();
        // <<< NUEVO: activar efecto y bloquear respawn >>>
        gEfectoChoque.Activar(dX, dY, 1.8f);
        gState = GameState::HoldDeathEffect;
        return;
    }

    // --- Meta fallida (no entra en cueva) ---
    if (ranaY >= ALTURA_ZONA * 13) {
        float espacio = ANCHO / 6.0f;
        float margenX = espacio * 0.20f;
        float anchoCueva = espacio * 0.6f;

        for (int i = 0; i < 6; i++) {
            float xInicioCueva = i * espacio + margenX;
            float xFinCueva = xInicioCueva + anchoCueva;
            if (ranaX + 28 >= xInicioCueva && ranaX + 28 <= xFinCueva) {
                if (!motor.CuevaEstaOcupada(i)) {
                    motor.OcuparCueva(i);
                    hud.ReiniciarTiempo();
                    rana = Rana();
                    centrarRana();
                    hud.SetScore(hud.GetScore() + 50);
                    hud.ResetearFilaAvance();
                    // <<< AUDIO: nueva ronda => rearmar aviso 20s >>>
                    Audio::resetRondaFlags();
                    return;
                }
            }
        }

        // muerte por meta invalida
        const float dX = ranaX + CHOQUE_OFFSET_X;  // << X del sprite de choque
        const float dY = ranaY + CHOQUE_OFFSET_Y;  // << Y del sprite de choque

        hud.PerderVida();
        hud.ResetearFilaAvance();
        Audio::resetRondaFlags();

        // <<< AUDIO: choque >>>
        Audio::playSfxChoque();
        gEfectoChoque.Activar(dX, dY, 1.8f);
        gState = GameState::HoldDeathEffect;
        return;
    }

    // --- Auto ---
    if (Colisiones::ColisionConAuto(ranaX, ranaY, motor.GetAutos())) {
        const float dX = ranaX + CHOQUE_OFFSET_X;  // << X del sprite de choque
        const float dY = ranaY + CHOQUE_OFFSET_Y;  // << Y del sprite de choque

        hud.PerderVida();
        hud.ResetearFilaAvance();
        Audio::resetRondaFlags();

        // <<< AUDIO: choque >>>
        Audio::playSfxChoque();
        gEfectoChoque.Activar(dX, dY, 1.8f);
        gState = GameState::HoldDeathEffect;
        return;
    }

    // --- Agua (tronco/tortuga) ---
    if (ranaY >= ALTURA_ZONA * 8 && ranaY < ALTURA_ZONA * 13) {
        bool hundida = false;
        bool sobreTronco  = Colisiones::EstaSobreTronco(ranaX, ranaY, motor.GetTroncos());
        bool sobreTortuga = Colisiones::EstaSobreTortuga(ranaX, ranaY, motor.GetTortugas(), hundida);
        bool aSalvo = sobreTronco || (sobreTortuga && !hundida);
        if (!aSalvo || ranaX < 0 || ranaX > ANCHO) {
            const float dX = ranaX + CHOQUE_OFFSET_X;  // << X del sprite de choque
            const float dY = ranaY + CHOQUE_OFFSET_Y;  // << Y del sprite de choque

            hud.PerderVida();
            hud.ResetearFilaAvance();
            Audio::resetRondaFlags();

            // <<< AUDIO: choque >>>
            Audio::playSfxChoque();
            gEfectoChoque.Activar(dX, dY, 1.8f);
            gState = GameState::HoldDeathEffect;
            return;
        }
        rana.SetPosicion(ranaX, ranaY);
    }

    hud.ActualizarScorePorAvance(ranaY);
}

// ============ Render de PAUSA (centrado, transparente, mouseable) ============
static void RenderPauseOverlay()
{
    // Fondo oscurecido
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0,0,0,0.55f);
    glBegin(GL_QUADS);
        glVertex2f(0,0); glVertex2f(ANCHO,0);
        glVertex2f(ANCHO,ALTO); glVertex2f(0,ALTO);
    glEnd();

    // Panel
    float pw = PAUSE_PANEL_W;
    float ph = PAUSE_PANEL_H;
    float px = (ANCHO - pw) * 0.5f;
    float py = (ALTO  * PAUSE_PANEL_Y) - ph*0.5f;

    glColor4f(0.10f, 0.10f, 0.10f, PAUSE_ALPHA);
    glBegin(GL_QUADS);
        glVertex2f(px,py); glVertex2f(px+pw,py);
        glVertex2f(px+pw,py+ph); glVertex2f(px,py+ph);
    glEnd();

    // Borde
    glColor3f(0,4,0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(px,py); glVertex2f(px+pw,py);
        glVertex2f(px+pw,py+ph); glVertex2f(px,py+ph);
    glEnd();
    glDisable(GL_BLEND);

    // Título centrado (con offsets)
    float titleW = StrokeWidth("PAUSA", PAUSE_TITLE_SCALE);
    float ttx = px + (pw - titleW)*0.5f + PAUSE_TITLE_OFFSET_X;
    float tty = py + ph - 46.0f + PAUSE_TITLE_OFFSET_Y;
    glColor3f(0,4,0);
    hud.DibujarTextoEscalable(ttx, tty, PAUSE_TITLE_SCALE, "PAUSA");

    // Opciones: 0 Reanudar / 1 Reiniciar Nivel / 2 Volver al Menu / 3 Salir
    const char* opts[] = { "1- Reanudar", "2- Reiniciar Nivel", "3- Volver al Menu", "4- Salir" };
    pauseItemRects.clear();
    for (int i=0;i<4;++i) {
        std::string s = opts[i];
        float w = StrokeWidth(s, PAUSE_MENU_SCALE);
        float y = (py + ph - PAUSE_FIRST_YOFF) - i*PAUSE_LINE_H;

        // offsets individuales por opción
        float tx = px + (pw - w)*0.5f + PAUSE_ITEM_OFFSET_X[i];
        float ty = y + PAUSE_ITEM_OFFSET_Y[i];

        if (i == gPauseIndex) glColor3f(1.0f, 0.95f, 0.2f);
        else                  glColor3f(1,1,1);

        hud.DibujarTextoEscalable(tx, ty, PAUSE_MENU_SCALE, s);

        // Rect clicable horizontal cómodo
        float padX = 36.0f, rh = 26.0f;
        Rect rr{ px + padX, ty - 22.0f, pw - padX*2.0f, rh };
        pauseItemRects.push_back(rr);
    }

    // Hint
    glColor3f(0.8f,0.8f,0.8f);
    std::string hint = "Click para seleccionar  |  ESC: reanudar";
    float hw = StrokeWidth(hint, PAUSE_HINT_SCALE);
    float htx = px + (pw - hw)*0.5f + PAUSE_HINT_OFFSET_X;
    float hty = py + 18.0f + PAUSE_HINT_OFFSET_Y;
    hud.DibujarTextoEscalable(htx, hty, PAUSE_HINT_SCALE, hint);
}

// ================= Render =================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (uiState == UiState::MENU) {
        // <<< AUDIO: asegurarnos de que la música del menú esté sonando >>>
        Audio::playMenuMusic(true);
        RenderMenu(); glutSwapBuffers(); return;
    } else if (uiState == UiState::INSTRUCTIONS) {
        // <<< AUDIO: también mantenemos la música en el submenú >>>
        Audio::playMenuMusic(true);
        RenderInstructions(); glutSwapBuffers(); return;
    }

    // Juego
    render.DibujarTodo();
    motor.Dibujar();

    const std::vector<RanaCuevita>& fijas = motor.GetRanasFijas();
    for (size_t i = 0; i < fijas.size(); ++i) fijas[i].Dibujar();

    // ==== NUEVO: mientras está el efecto de choque, NO dibujar la rana ====
    if (gState != GameState::HoldDeathEffect) {
        rana.Dibujar();
    }
    hud.Dibujar();

    // ==== NUEVO: dibujar el efecto encima del escenario ====
    // IMPORTANTE: reiniciar la matriz para que CHOQUE_OFFSET_X/Y afecten DIRECTO
    // y no hereden transformaciones previas de otros dibujados.
    glPushMatrix();
    glLoadIdentity();
    gEfectoChoque.Dibujar();
    glPopMatrix();

    drawFadeOverlay(fadeAlpha);

    if (gState == GameState::HoldGameOver) {
        float x = (ANCHO / 2.0f) - 158.0f;
        float y = (ALTO  / 2.0f) + 31.0f;
        float escala = 2.8f;
        hud.DibujarGameOver(x, y, escala);
    }

    if (gPaused) RenderPauseOverlay();

    glutSwapBuffers();
}

// ================= Ciclo =================
void actualizarAnimacion(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    if (lastTimeMs == 0) lastTimeMs = now;
    float dt = (now - lastTimeMs) / 1000.0f;
    lastTimeMs = now;

    // Fades MENÚ -> GAME
    if (uiState == UiState::MENU || menuFade != MenuFade::Idle) {
        if (menuFade == MenuFade::FadingOutToGame) {
            fadeAlpha += FADE_SPEED * dt;
            if (fadeAlpha >= 1.0f) {
                fadeAlpha = 1.0f;
                uiState = UiState::GAME;
                gState  = GameState::Playing;
                centrarRana();
                hud.ReiniciarTiempo();
                hud.ResetearFilaAvance();
                // <<< AUDIO: al entrar al juego parar la música del menú y rearmar aviso 20s >>>
                Audio::stopMenuMusic(200);
                Audio::resetRondaFlags();
                menuFade = MenuFade::GameFadingIn;
            }
        } else if (menuFade == MenuFade::GameFadingIn) {
            fadeAlpha -= FADE_SPEED * dt;
            if (fadeAlpha <= 0.0f) { fadeAlpha = 0.0f; menuFade = MenuFade::Idle; }
        }
    }

    // Juego + fades in-game
    if (uiState == UiState::GAME && menuFade == MenuFade::Idle) {
        // <<< CAMBIO MÍNIMO: que todo siga moviéndose durante el efecto de choque >>>
        if (!gPaused) {
            if (gState == GameState::Playing) {
                motor.Actualizar();
                verificarEstadoJuego();
            } else if (gState == GameState::HoldDeathEffect) {
                motor.Actualizar(); // carriles siguen activos mientras parpadea el sprite
            }
        }

        switch (gState) {
            case GameState::FadingOutLevelUp:
                fadeAlpha += FADE_SPEED * dt;
                if (fadeAlpha >= 1.0f) { fadeAlpha = 1.0f; performLevelUp(); gState = GameState::FadingIn; }
                break;

            case GameState::FadingOutGameOver:
                fadeAlpha += FADE_SPEED * dt;
                if (fadeAlpha >= 1.0f) {
                    fadeAlpha = 1.0f; 
                    holdTimer = GAMEOVER_HOLD; 
                    gState = GameState::HoldGameOver;
                    // <<< AUDIO: disparar sfx de GAME OVER definitivo >>>
                    Audio::playSfxGameOver();
                }
                break;

            case GameState::HoldGameOver:
                holdTimer -= dt;
                if (holdTimer <= 0.0f) { performGameOverReset(); gState = GameState::FadingIn; }
                break;

            case GameState::FadingIn:
                fadeAlpha -= FADE_SPEED * dt;
                if (fadeAlpha <= 0.0f) { fadeAlpha = 0.0f; gState = GameState::Playing; }
                break;

            // ==== NUEVO: esperar a que termine el efecto de choque antes del respawn ====
            case GameState::HoldDeathEffect:
                gEfectoChoque.Actualizar();
                if (!gEfectoChoque.EstaActivo()) {
                    if (hud.SinVidas()) {
                        gState = GameState::FadingOutGameOver;
                    } else {
                        centrarRana();
                        gState = GameState::Playing;
                    }
                }
                break;

            case GameState::Playing:
            default: break;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, actualizarAnimacion, 0);
}

// ================= Entrada =================
void keyboard(unsigned char key, int x, int y) {
    // Sólo usamos ESC para abrir/cerrar PAUSA; todo lo demás con mouse
    if (uiState == UiState::GAME && menuFade == MenuFade::Idle && key == 27) {
        gPaused = !gPaused;
        if (gPaused) gPauseIndex = -1;
        glutPostRedisplay();
        return;
    }

    // Controles normales del juego (si no hay pausa ni fade)
    if (uiState != UiState::GAME || menuFade != MenuFade::Idle || gState != GameState::Playing || gPaused) return;

    switch (key) {
        case 'w': case 'W':
            rana.MoverArriba();
            if (Audio::SFX_Salto) Audio::playSFX(Audio::SFX_Salto, 0, -1); // sonido
            break;
        case 's': case 'S':
            rana.MoverAbajo();
            if (Audio::SFX_Salto) Audio::playSFX(Audio::SFX_Salto, 0, -1);
            break;
        case 'a': case 'A':
            rana.MoverIzquierda();
            if (Audio::SFX_Salto) Audio::playSFX(Audio::SFX_Salto, 0, -1);
            break;
        case 'd': case 'D':
            rana.MoverDerecha();
            if (Audio::SFX_Salto) Audio::playSFX(Audio::SFX_Salto, 0, -1);
            break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    float aspectOriginal = (float)ANCHO / (float)ALTO;
    float aspectWindow   = (float)w / (float)h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (aspectWindow > aspectOriginal) {
        gVPW = (int)(aspectOriginal * h);
        gVPH = h;
        gVPX = (w - gVPW) / 2;
        gVPY = 0;
    } else {
        gVPW = w;
        gVPH = (int)(w / aspectOriginal);
        gVPY = (h - gVPH) / 2;
        gVPX = 0;
    }
    glViewport(gVPX, gVPY, gVPW, gVPH);

    gluOrtho2D(0, ANCHO, 0, ALTO);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, ANCHO, 0, ALTO);

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    centrarRana();
    lastTimeMs = glutGet(GLUT_ELAPSED_TIME);

    // <<< TAMAÑO DEL SPRITE DE CHOQUE >>>
    // Control centralizado en la clase EfectoChoque:
    gEfectoChoque.SetEscala(CHOQUE_ESCALA);
}

// --- Prototipo necesario para el callback del timer de GLUT ---
void actualizarAnimacion(int);

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(ANCHO, ALTO);
    glutCreateWindow("Frogger");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, actualizarAnimacion, 0);
    glutKeyboardFunc(keyboard);

    // mouse
    glutPassiveMotionFunc(onMouseMove);
    glutMouseFunc(onMouseClick);

    // ==== Inicializar audio y cargar el SFX ====
    if (Audio::init()) {
        // Carga centralizada (música menú + sfx). Ajusta rutas si los moviste.
        Audio::cargarRecursos(
            "MusicaManu.mp3",
            "SaltoRana.mp3",
            "AudioBarra20s.mp3",
            "AudioPasasNivel.mp3",
            "AudioGameOver.mp3",
            "Mueres.mp3"          // << NUEVO: SFX de choque
        );
        // Reproducir música del menú desde el inicio
        Audio::playMenuMusic(true);
        // Liberar audio al salir
        atexit(Audio::quit);
    }

    glutMainLoop();
    return 0;
}

