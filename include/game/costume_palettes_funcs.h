#ifndef GAME_COSTUME_PALETTES_FUNCS_H
#define GAME_COSTUME_PALETTES_FUNCS_H

typedef struct CostumePalettes CostumePalettes;
typedef struct Palette Palette;

#ifdef __cplusplus
extern "C" {
#endif
void CostumePalettes_Copy(CostumePalettes *costume, Palette *first, Palette *second, Palette *third);
CostumePalettes *CostumePalettes_Ctor(CostumePalettes *costume);
void CostumePalettes_Dtor(CostumePalettes *costume, int flags);
#ifdef __cplusplus
}
#endif

#endif
