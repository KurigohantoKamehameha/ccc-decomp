#include "game/palette_list.h"

struct Elem { void *ptr; int type; };

extern "C" {
void Palette16x16_Dtor(void *, int);
void Palette16x32_Dtor(void *, int);
void Palette256x16_Dtor(void *, int);
void Palette256x32_Dtor(void *, int);
void __vec_delete(void *, int, int, void (*)(void *), int, int);
void PaletteList_Clear(PaletteList *);
}
void PaletteList_Clear(PaletteList *v) {
    int i;
    for (i = v->count - 1; i >= 0; i--) {
        int type = ((Elem *)v->entries)[i].type; void *p = ((Elem *)v->entries)[i].ptr;
        if (p) {
            switch (type) {
            case 0: Palette16x16_Dtor((void *)p, 3); break;
            case 1: Palette16x32_Dtor((void *)p, 3); break;
            case 2: Palette256x16_Dtor((void *)p, 3); break;
            case 3: Palette256x32_Dtor((void *)p, 3); break;
            }
            ((Elem *)v->entries)[i].ptr = 0;
        }
        ((Elem *)v->entries)[i].type = -1;
    }
    if (((Elem *)v->entries)) { __vec_delete(((Elem *)v->entries), -1, 8, 0, 1, 0); v->entries = 0; }
    v->count = 0;
}
