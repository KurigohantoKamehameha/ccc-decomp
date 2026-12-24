#ifndef GAME_PALETTE_LIST_FUNCS_H
#define GAME_PALETTE_LIST_FUNCS_H

struct PaletteList;

extern "C" {
void PaletteList_Clear(PaletteList *paletteList);
int PaletteList_CopyFromTextures(PaletteList *paletteList, void *e, int n, unsigned char pooled);
PaletteList *PaletteList_Ctor(PaletteList *paletteList);
void PaletteList_Dtor(void *p, int flag);
}

#endif
