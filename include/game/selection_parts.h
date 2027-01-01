#ifndef GAME_SELECTION_PARTS_H
#define GAME_SELECTION_PARTS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/layout_funcs.h"

extern int g_ShopBgParts[3], g_ShopMenuFontParts[3];

typedef struct Selection { int current; } Selection;
typedef struct SelectScreen {
    char pad0[0x48];
    REF(void) f48;
    char pad4C[0x70];
    int fBC;
    char padC0[0x8];
    int fC8;
    char padCC[0x1C];
    int fE8;
    char padEC[0x154];
    char layout[0xCC4 - 0x240];
    Selection selection;
} SelectScreen;

static inline void BindPart(SelectScreen *s, const int *ids, int slot, int index)
{
    Addr id = ids[index];
    Addr a = Layout_FindPart((Layout *)s->layout, (const char *)AS_POINTER(ids[slot]));
    Addr b = Layout_FindPart((Layout *)s->layout, (const char *)id);
    Layout_BindSwapX((Layout *)s->layout, a, b);
}

#endif
