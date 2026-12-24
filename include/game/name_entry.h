#ifndef GAME_NAME_ENTRY_H
#define GAME_NAME_ENTRY_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/popup_dialog.h"
#include "game/scroll_bar.h"

typedef struct NameEntryParams {
    int index;
    char givenName[12];
    char familyName[12];
    char nickName[12];
    unsigned char tableColumn;
    unsigned char tableRow;
#ifdef __cplusplus
    NameEntryParams() {}
    NameEntryParams(const NameEntryParams &o) { index = o.index; for (int i = 0; i < 12; i++) givenName[i] = o.givenName[i]; for (int i = 0; i < 12; i++) familyName[i] = o.familyName[i]; for (int i = 0; i < 12; i++) nickName[i] = o.nickName[i]; tableColumn = o.tableColumn; tableRow = o.tableRow; }
#endif
} NameEntryParams;

typedef struct NameEntry {
    char f0[0x8];
    char f8[0x8];
    int f10;
    char pad14[0x20];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int f48;
    char pad4C[0x14];
    Layout layout;
    PopupDialog dialog;
    ScrollBar scrollBar;
    FileRef text;
    char f28C[12];
    int f298;
    int f29C;
    int f2A0;
    void * f2A4;
    StateProp state;
    NameEntryParams params;
    char pad2E8[0x8];
    char f2F0[32];
    int f310;
    int f314;
    char pad318[0x4];
    int f31C;
    char pad320[0x8];
    int f328;
    int f32C;
    int f330;
    int f334;
    char pad338[0x4];
    int f33C;
    unsigned char f340;
    unsigned char f341;
    char pad342[0xE];
} NameEntry;

#endif
