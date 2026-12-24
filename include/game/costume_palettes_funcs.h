#ifndef GAME_COSTUME_PALETTES_FUNCS_H
#define GAME_COSTUME_PALETTES_FUNCS_H

typedef struct CostumePalettes CostumePalettes;
typedef struct Palette Palette;

#ifdef __cplusplus
extern "C" {
#endif
void CostumePalettes_Copy(CostumePalettes *param_1, Palette *palette, Palette *palette2, Palette *palette22);
int CostumePalettes_Ctor(int p0);
void CostumePalettes_Dtor(int p0, int p1);
#ifdef __cplusplus
}
#endif

#endif
