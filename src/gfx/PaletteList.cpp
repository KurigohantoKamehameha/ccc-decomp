#include "game/addr.h"
#include "game/new_size.h"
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
#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/palette.h"

extern "C" {
void __vec_delete(void *, int, int, void (*)(void *), int, int);
void *func_0898854C(char *, int, int, void (*)(void), int);
void *__vec_new(int, int, int, void (*)(void));
}

void PaletteList_Clear(PaletteList *paletteList)
{
    int i;
    for (i = paletteList->count - 1; i >= 0; i--) {
        int kind = ((PaletteListEntry *)paletteList->entries)[i].kind;
        void *palette = ((PaletteListEntry *)paletteList->entries)[i].palette;
        if (palette) {
            switch (kind) {
            case PALETTE_16_COLORS_16BIT:
                Palette16x16_Dtor((void *)palette, 3);
                break;
            case PALETTE_16_COLORS_32BIT:
                Palette16x32_Dtor((void *)palette, 3);
                break;
            case PALETTE_256_COLORS_16BIT:
                Palette256x16_Dtor((void *)palette, 3);
                break;
            case PALETTE_256_COLORS_32BIT:
                Palette256x32_Dtor((void *)palette, 3);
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

void PaletteList_Dtor(void *paletteList, int flag)
{
    if (paletteList && (flag & 1))
        Mem_Free(paletteList);
}

struct Base {
    static void *operator new(NewSize n) { return Mem_New(n); }

    static void *operator new(NewSize n, int k) { return Heap3_NewTagged(n, k); }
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

inline PaletteListEntry *NewPool(int count)
{
    PaletteListEntry *entry = 0;
    int n;
    Addr mem = (Addr)Heap3_NewArrayTagged((n = count) * 8 + g_ArrayHeaderSize, 1);
    if (mem) {
        int zd = g_ArrayHeaderSize;
        entry = (PaletteListEntry *)func_0898854C((char *)(mem + zd), n, 8, (void (*)())PaletteSlot_Ctor, 0);
    }
    return entry;
}

int PaletteList_CopyFromTextures(PaletteList *paletteList, void *entries, int count, unsigned char pooled)
{
    if (!entries || count <= 0)
        return 0;
    PaletteListEntry *entry;
    if (pooled)
        entry = NewPool(count);
    else
        entry = (PaletteListEntry *)__vec_new(0, count, 8, (void (*)())PaletteSlot_Ctor);
    if (!entry)
        return 0;
    paletteList->entries = (PaletteListEntry *)entry;
    paletteList->count = count;
    for (int i = 0; i < count; i++) {
        Palette *header = ((TexRef *)entries)[i].texture->palette;
        int kind = Palette_GetKind(header);
        switch (kind) {
        case PALETTE_16_COLORS_16BIT: {
            P0 *palette;
            if (pooled)
                palette = new (1) P0;
            else
                palette = new P0;
            if (palette && Palette_Copy16x16((Palette *)header, palette))
                ((PaletteListEntry *)paletteList->entries)[i].palette = palette;
            ((PaletteListEntry *)paletteList->entries)[i].kind = kind;
            break;
        }
        case PALETTE_16_COLORS_32BIT: {
            P1 *palette;
            if (pooled)
                palette = new (1) P1;
            else
                palette = new P1;
            if (palette && Palette_Copy16x32((Palette *)header, (Addr)palette))
                ((PaletteListEntry *)paletteList->entries)[i].palette = palette;
            ((PaletteListEntry *)paletteList->entries)[i].kind = kind;
            break;
        }
        case PALETTE_256_COLORS_16BIT: {
            P2 *palette;
            if (pooled)
                palette = new (1) P2;
            else
                palette = new P2;
            if (palette && Palette_Copy256x16((Palette *)header, palette))
                ((PaletteListEntry *)paletteList->entries)[i].palette = palette;
            ((PaletteListEntry *)paletteList->entries)[i].kind = kind;
            break;
        }
        case PALETTE_256_COLORS_32BIT: {
            P3 *palette;
            if (pooled)
                palette = new (1) P3;
            else
                palette = new P3;
            if (palette && Palette_Copy256x32((Palette *)header, palette))
                ((PaletteListEntry *)paletteList->entries)[i].palette = palette;
            ((PaletteListEntry *)paletteList->entries)[i].kind = kind;
            break;
        }
        }
    }
    return 1;
}

PaletteListEntry *PaletteSlot_Ctor(PaletteListEntry *paletteListEntry)
{
    paletteListEntry->palette = 0;
    paletteListEntry->kind = -1;
    return paletteListEntry;
}
