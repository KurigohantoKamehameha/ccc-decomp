#ifndef GAME_MAIN_MENU_H
#define GAME_MAIN_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/gauge.h"
#include "game/file_ref.h"

typedef struct MainMenuParams {
    int f0;
    float f4;
#ifdef __cplusplus
    MainMenuParams() {}
    MainMenuParams(const MainMenuParams &o) { f0 = o.f0; f4 = o.f4; }
#endif
} MainMenuParams;

typedef struct MainMenu {
    int f0;
    int f4;
    char pad8[0x118];
    Layout layout120;
    Layout layout180;
    Surface surfaces1E0[3];
    Surface surface2D0;
    Surface surface320;
    Surface surface370;
    Gauge gauges[3];
    FileRef text;
    int f48C;
    int f490;
    int f494;
    int f498;
    unsigned char f49C;
    char pad49D[0x3];
    char f4A0[4];
    char f4A4[8];
    char f4AC[4];
    char f4B0;
    char f4B1;
    char pad4B2[0x2];
    StateProp state;
    MainMenuParams params;
    unsigned char f4D0;
    unsigned char f4D1;
    char pad4D2[0xE];
} MainMenu;

#endif
