#include "game/bg_field.h"

typedef struct M { int pad[2]; int f8; } M;
typedef struct E { unsigned int flags; char pad[0x10]; M *m; char pad2[0x150 - 0x18]; int f150; char pad3[0x6C0 - 0x154]; } E;


void PaletteList_CopyFromTextures(BgFieldPalette *, int, int, int);
void BgField_StartPaletteFade(BgField *o, int a, int b, int c)
{
    int i;
    for (i = 0; i < 5; i++) {
        E *e = &((E *)o->models)[i];
        if (e && (e->flags & 1)) {
            M *m = e->m;
            int x = e->f150;
            if (m == 0 || x == 0) continue;
            PaletteList_CopyFromTextures(&o->palettes[i], x, m->f8, 0);
        }
    }
    o->paletteFrom = a;
    o->paletteTo = b;
    o->paletteDuration = c;
    o->paletteFadeActive = 1;
}
