#ifndef GAME_NAME_ENTRY_H
#define GAME_NAME_ENTRY_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/asset_buffer.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/popup_dialog.h"
#include "game/scroll_bar.h"

typedef struct NameEntryParams {
    int index;
    char givenName[12];
    char familyName[12];
    char nickName[12];
    unsigned char started;
    unsigned char finished;
#ifdef __cplusplus
    NameEntryParams() {}
    NameEntryParams(const NameEntryParams &o) { index = o.index; for (int i = 0; i < 12; i++) givenName[i] = o.givenName[i]; for (int i = 0; i < 12; i++) familyName[i] = o.familyName[i]; for (int i = 0; i < 12; i++) nickName[i] = o.nickName[i]; started = o.started; finished = o.finished; }
#endif
} NameEntryParams;

typedef struct NameEntry {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int files;
    AssetBuffer kanji;
    char pad54[0xC];
    Layout layout;
    PopupDialog dialog;
    ScrollBar scrollBar;
    FileRef text;
    char kanjiTable[12];
    int kanjiRow;
    int kanjiScroll;
    int kanjiKey;
    REF(void) strings;
    ScreenState state;
    NameEntryParams params;
    char pad2E8[0x8];
    Vec2A cursorOffset;
    Vec2A f300;
    int column;
    int tab;
    int prevColumn;
    int prevTab;
    int savedColumn;
    int savedTab;
    int familyCursor;
    int givenCursor;
    int nickCursor;
    int error;
    int lastColumn;
    int tableMode;
    unsigned char edited;
    bool tableOpen;
    unsigned char scrollLocked;
    char pad343[0xD];
} NameEntry;

#endif
