#ifndef GAME_COSTUME_PALETTES_FUNCS_H
#define GAME_COSTUME_PALETTES_FUNCS_H

struct CostumePalettes;
struct Palette;

extern "C" {
void CostumePalettes_Copy(CostumePalettes *param_1, Palette *palette, Palette *palette2, Palette *palette22);
int CostumePalettes_Ctor(int p0);
void CostumePalettes_Dtor(int p0, int p1);
}

#endif
