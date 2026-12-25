#include "game/palette_list.h"
#include "game/heap3_funcs.h"
#include "game/mem_funcs.h"
#include "game/mem_globals.h"
#include "game/palette16x16_funcs.h"
#include "game/palette16x32_funcs.h"
#include "game/palette256x16_funcs.h"
#include "game/palette256x32_funcs.h"
#include "game/palette_funcs.h"
#include "game/palette_list_funcs.h"
#include "game/palette_slot_funcs.h"

extern "C" {
void __vec_delete(void *, int, int, void (*)(void *), int, int);
void *func_0898854C(char *, int, int, void (*)(void), int);
void *__vec_new(int, int, int, void (*)(void));
}

void PaletteList_Clear(PaletteList *paletteList)
{
    int i;
    for (i = paletteList->count - 1; i >= 0; i--) {
        int type = ((PaletteListEntry *)paletteList->entries)[i].kind;
        void *p = ((PaletteListEntry *)paletteList->entries)[i].palette;
        if (p) {
            switch (type) {
            case 0:
                Palette16x16_Dtor((void *)p, 3);
                break;
            case 1:
                Palette16x32_Dtor((void *)p, 3);
                break;
            case 2:
                Palette256x16_Dtor((void *)p, 3);
                break;
            case 3:
                Palette256x32_Dtor((void *)p, 3);
                break;
            }
            ((PaletteListEntry *)paletteList->entries)[i].palette = 0;
        }
        ((PaletteListEntry *)paletteList->entries)[i].kind = -1;
    }
    if (((PaletteListEntry *)paletteList->entries)) {
        __vec_delete(((PaletteListEntry *)paletteList->entries), -1, 8, 0, 1, 0);
        paletteList->entries = 0;
    }
    paletteList->count = 0;
}

PaletteList *PaletteList_Ctor(PaletteList *paletteList)
{
    paletteList->entries = 0;
    paletteList->count = 0;
    return paletteList;
}

void PaletteList_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct Hd;

struct Base {
    static void *operator new(unsigned n) { return Mem_New(n); }

    static void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); }
};

struct P0 : Base {
    char b[0x20];

    P0() { Palette16x16_Ctor(this); }
};

struct P1 : Base {
    char b[0x40];

    P1() { Palette16x32_Ctor(this); }
};

struct P2 : Base {
    char b[0x200];

    P2() { Palette256x16_Ctor(this); }
};

struct P3 : Base {
    char b[0x400];

    P3() { Palette256x32_Ctor(this); }
};

struct T {
    char p[12];
    Hd *h;
};

struct E {
    char p[20];
    T *t;
};

inline PaletteListEntry *NewPool(int m)
{
    PaletteListEntry *entry = 0;
    int n;
    int p = (int)Heap3_NewArrayTagged((n = m) * 8 + g_ArrayHeaderSize, 1);
    if (p) {
        int zd = g_ArrayHeaderSize;
        entry = (PaletteListEntry *)func_0898854C((char *)(p + zd), n, 8, (void (*)())PaletteSlot_Ctor, 0);
    }
    return entry;
}

int PaletteList_CopyFromTextures(PaletteList *paletteList, void *e, int n, unsigned char pooled)
{
    if (!((E *)e) || n <= 0)
        return 0;
    PaletteListEntry *entry;
    if (pooled)
        entry = NewPool(n);
    else
        entry = (PaletteListEntry *)__vec_new(0, n, 8, (void (*)())PaletteSlot_Ctor);
    if (!entry)
        return 0;
    paletteList->entries = (PaletteListEntry *)entry;
    paletteList->count = n;
    for (int i = 0; i < n; i++) {
        Hd *header = ((E *)e)[i].t->h;
        int k = Palette_GetKind((Palette *)header);
        switch (k) {
        case 0: {
            P0 *p;
            if (pooled)
                p = new (1) P0;
            else
                p = new P0;
            if (p && Palette_Copy16x16((Palette *)header, p))
                ((PaletteListEntry *)paletteList->entries)[i].palette = p;
            ((PaletteListEntry *)paletteList->entries)[i].kind = k;
            break;
        }
        case 1: {
            P1 *p;
            if (pooled)
                p = new (1) P1;
            else
                p = new P1;
            if (p && Palette_Copy16x32((Palette *)header, (int)p))
                ((PaletteListEntry *)paletteList->entries)[i].palette = p;
            ((PaletteListEntry *)paletteList->entries)[i].kind = k;
            break;
        }
        case 2: {
            P2 *p;
            if (pooled)
                p = new (1) P2;
            else
                p = new P2;
            if (p && Palette_Copy256x16((Palette *)header, p))
                ((PaletteListEntry *)paletteList->entries)[i].palette = p;
            ((PaletteListEntry *)paletteList->entries)[i].kind = k;
            break;
        }
        case 3: {
            P3 *p;
            if (pooled)
                p = new (1) P3;
            else
                p = new P3;
            if (p && Palette_Copy256x32((Palette *)header, p))
                ((PaletteListEntry *)paletteList->entries)[i].palette = p;
            ((PaletteListEntry *)paletteList->entries)[i].kind = k;
            break;
        }
        }
    }
    return 1;
}
