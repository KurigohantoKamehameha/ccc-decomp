#ifndef GAME_MAIN_MENU_H
#define GAME_MAIN_MENU_H

#include "game/bool.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/gauge.h"
#include "game/file_ref.h"

typedef struct MainMenuParams {
    int page;
    float f4;
#ifdef __cplusplus
    MainMenuParams() {}
    MainMenuParams(const MainMenuParams &o) { page = o.page; f4 = o.f4; }
#endif
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const MainMenuParams &o) const { return page == o.page && f4 == o.f4; }
    bool operator!=(const MainMenuParams &o) const { return !(*this == o); }
#endif
} MainMenuParams;

typedef struct MainMenu {
    char pad0[0x120];
    Layout mainLayout;
    Layout textLayout;
    Surface slashes[3];
    Surface partnerImage;
    Surface playerImage;
    Surface sgImage;
    Gauge gauges[3];
    FileRef text;
    int selection;
    int f490;
    int moveDir;
    int f498;
    unsigned char equipRequested;
    char pad49D[0x3];
    char itemPage[4];
    char savePage[8];
    char statusPage[4];
    char equipPage;
    char sgPage;
    char pad4B2[0x2];
    ScreenState state;
    MainMenuParams params;
    unsigned char saveFinished;
    unsigned char f4D1;
    char pad4D2[0xE];
} MainMenu;

#endif
