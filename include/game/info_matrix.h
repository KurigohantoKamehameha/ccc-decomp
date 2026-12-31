#ifndef GAME_INFO_MATRIX_H
#define GAME_INFO_MATRIX_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/scroll_bar.h"
#include "game/menu_groups.h"
#include "game/file_ref.h"

typedef struct InfoMatrixParams {
    int chara;
    int scroll;
    int slot;
    unsigned char finished;
    ByteFlag fD;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const InfoMatrixParams &o) const { return chara == o.chara && scroll == o.scroll && slot == o.slot && finished == o.finished && fD == o.fD; }
    bool operator!=(const InfoMatrixParams &o) const { return !(*this == o); }
#endif
} InfoMatrixParams;

// The text file of a character: its pages, then their titles.
typedef struct InfoMatrixText {
    int id;
    char pages[16][0x1800];
    char titles[16][0x44];
} InfoMatrixText;

typedef struct InfoMatrix {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    Layout tabLayout;
    Layout mainLayout;
    Layout layout170;
    Surface charaIcons[8];
    Surface numbers[8];
    Surface icons[5];
    Surface surfaces860[8];
    Surface surfacesAE0[13];
    Surface surfacesEF0[3];
    Surface surfacesFE0[3];
    Surface matrixIcon;
    Surface surfaces1120[3];
    ScreenState state;
    InfoMatrixParams params;
    char pad1234[0xC];
    Layout indicator1240;
    Layout indicator12A0;
    int openStep;
    int tab;
    int viewMode;
    int charaPanelState;
    int openedFromGame;
    FileRef text;
    char rules[0x64];
    char head[4][32];
    char lines[10][128];
    signed char f1904[5];
    char pad1909[0x3];
    REF(InfoMatrixText) texts[8];
    MenuGroups current;
    MenuGroups groups[8];
    char pad61BC[0x4];
    ScrollBar scrollBar;
    int level;
    int startChara;
    bool tabMoving;
    char pad6259[0x7];
} InfoMatrix;

#endif
