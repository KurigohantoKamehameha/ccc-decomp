#ifndef GAME_PALETTE_LIST_FUNCS_H
#define GAME_PALETTE_LIST_FUNCS_H

typedef struct PaletteList PaletteList;

#ifdef __cplusplus
extern "C" {
#endif
void PaletteList_Clear(PaletteList *paletteList);
int PaletteList_CopyFromTextures(PaletteList *paletteList, void *entries, int count, unsigned char pooled);
PaletteList *PaletteList_Ctor(PaletteList *paletteList);
void PaletteList_Dtor(void *paletteList, int flag);
#ifdef __cplusplus
}
#endif

#endif
