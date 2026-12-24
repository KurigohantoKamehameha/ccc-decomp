#include "game/palette_list.h"

extern "C" {
void Palette16x16_Dtor(void *, int);
void Palette16x32_Dtor(void *, int);
void Palette256x16_Dtor(void *, int);
void Palette256x32_Dtor(void *, int);
void __vec_delete(void *, int, int, void (*)(void *), int, int);
void PaletteList_Clear(PaletteList *);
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
