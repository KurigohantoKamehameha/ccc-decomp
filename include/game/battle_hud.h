#ifndef GAME_BATTLE_HUD_H
#define GAME_BATTLE_HUD_H

#include "game/layout.h"
#include "game/panel_surface.h"

typedef struct HudMarker {
    unsigned char on;
    int unit;
    int x;
    int y;
    int z;
    int next;
    int value;
    int digits;
} HudMarker;

typedef struct HudSlot {
    int a;
    int b;
    int c;
    int d;
    int e;
} HudSlot;

typedef struct HudMark {
    unsigned char on;
    int time;
} HudMark;

typedef struct HudTurn {
    int id;
    int time;
    int state;
} HudTurn;

typedef struct BattleHud {
    Layout l0;
    Layout l60;
    Layout lC0[2];
    Layout l180;
    Layout l1E0;
    Layout l240[2];
    Layout l300;
    Layout l360;
    Layout l3C0;
    Layout l420;
    Layout l480;
    Surface f4E0[2];
    char f580[0x30];
    char f5B0[0x30];
    char f5E0[0x130];
    char f710[0xC];
    unsigned char f71C;
    char pad71D[0x3];
    int f720;
    int f724;
    int f728;
    int f72C;
    const char *f730;
    int f734;
    int f738;
    int f73C;
    int f740;
    unsigned char f744;
    unsigned char f745;
    int f748;
    HudMarker f74C[2];
    HudMarker f78C[2];
    unsigned char f7CC[5];
    float f7D4[5];
    int f7E8;
    int f7EC;
    unsigned char f7F0;
    int f7F4;
    int f7F8[3];
    int f804[3];
    int f810;
    unsigned char f814;
    int f818;
    int f81C;
    int f820[6];
    unsigned char f838;
    int f83C;
    int f840;
    int f844;
    int f848;
    int f84C;
    int f850;
    int f854;
    int f858;
    int f85C;
    int f860;
    int f864;
    int f868;
    int f86C;
    int f870;
    int f874;
    int f878;
    int f87C;
    int f880;
    int f884;
    int f888;
    int f88C;
    int f890;
    int f894;
    HudSlot f898[2];
    HudMark f8C0[6];
    HudTurn f8F0[2];
    unsigned char f908;
    char pad909[0x3];
    int f90C;
    unsigned char f910;
    char pad911[0xF];
    Layout l920;
    char f980[0x90];
    char fA10[0xC0];
    int fAD0;
    int fAD4;
    int fAD8;
    unsigned char fADC;
    int fAE0;
    char padAE4[0xC];
} BattleHud;

#endif
