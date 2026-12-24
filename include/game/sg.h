#ifndef GAME_SG_H
#define GAME_SG_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/fade_rect.h"
#include "game/scroll_bar.h"
#include "game/int_ring.h"

typedef struct SgAsset {
    int pakName;
    int txbName;
    int kind;
    int chara;
    int step;
    int bank;
    unsigned char loaded;
    char pad19[0x7];
} SgAsset;

typedef struct SgItem {
    char pad0[0x30];
    int f30;
    char pad34[0x2C];
} SgItem;

typedef struct SgLine {
    char pad0[0x40];
} SgLine;

typedef struct SgText {
    char pad0[0x800];
} SgText;

typedef struct SgParams {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    unsigned char started;
    unsigned char f15;
    unsigned char f16;
    unsigned char f17;
#ifdef __cplusplus
    SgParams() {}
    SgParams(const SgParams &o) { f0 = o.f0; f4 = o.f4; f8 = o.f8; fC = o.fC; f10 = o.f10; started = o.started; f15 = o.f15; f16 = o.f16; f17 = o.f17; }
#endif
} SgParams;

typedef struct Sg {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    Layout layoutB0;
    Layout layout110;
    Layout profileLayout;
    Layout profileBarLayout;
    StateProp state;
    SgParams params;
    char pad25C[0x4];
    Layout indicator;
    SgAsset asset;
    FadeRect fade;
    ScrollBar scrollBar;
    SgItem items[12];
    SgLine lines[22];
    SgText texts[5];
    char list[4];
    char pad35A4[0x8C];
    int entryIds[18];
    int entryImages[9];
    int entryCount;
    IntRing rings[4];
    int mode;
    int openMode;
    int openChara;
    int f36EC;
    unsigned char f36F0;
    char pad36F1[0xF];
} Sg;

#endif
