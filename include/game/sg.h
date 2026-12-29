#ifndef GAME_SG_H
#define GAME_SG_H

#include "game/bool.h"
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
    int flag;
    char pad4[0x3C];
} SgLine;

typedef struct SgText {
    char pad0[0x800];
} SgText;

typedef struct SgParams {
    int entry;
    int menuRow;
    int voiceRow;
    int scroll;
    int textPage;
    unsigned char started;
    unsigned char finished;
    unsigned char f16;
    unsigned char imageShown;
#ifdef __cplusplus
    SgParams() {}
    SgParams(const SgParams &o) { entry = o.entry; menuRow = o.menuRow; voiceRow = o.voiceRow; scroll = o.scroll; textPage = o.textPage; started = o.started; finished = o.finished; f16 = o.f16; imageShown = o.imageShown; }
#endif
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const SgParams &o) const { return entry == o.entry && menuRow == o.menuRow && voiceRow == o.voiceRow && scroll == o.scroll && textPage == o.textPage && started == o.started && finished == o.finished && f16 == o.f16 && imageShown == o.imageShown; }
    bool operator!=(const SgParams &o) const { return !(*this == o); }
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
    ScreenState state;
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
    int savedVoice;
    unsigned char profileReady;
    char pad36F1[0xF];
} Sg;

#endif
