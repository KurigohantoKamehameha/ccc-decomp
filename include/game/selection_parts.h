#ifndef GAME_SELECTION_PARTS_H
#define GAME_SELECTION_PARTS_H

extern int g_ShopBgParts[3], g_ShopMenuFontParts[3];
extern int Layout_FindPart(void *, int);
extern void Layout_ResetParts(void *);
extern void Layout_BindSwapX(void *, int, int);

typedef struct Selection { int current; } Selection;
typedef struct SelectScreen {
    char pad0[0x48];
    void * f48;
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
    int id = ids[index];
    int a = Layout_FindPart(s->layout, ids[slot]);
    int b = Layout_FindPart(s->layout, id);
    Layout_BindSwapX(s->layout, a, b);
}

#endif
