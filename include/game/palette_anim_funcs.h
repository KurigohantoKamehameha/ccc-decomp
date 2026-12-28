#ifndef GAME_PALETTE_ANIM_FUNCS_H
#define GAME_PALETTE_ANIM_FUNCS_H

typedef struct PaletteAnim PaletteAnim;
typedef struct Texture Texture;

#ifdef __cplusplus
extern "C" {
#endif
void PaletteAnim_Apply(PaletteAnim *paletteAnim);
void PaletteAnim_Clear(PaletteAnim *paletteAnim);
PaletteAnim *PaletteAnim_Ctor(PaletteAnim *paletteAnim);
void PaletteAnim_Detach(PaletteAnim *paletteAnim);
void PaletteAnim_Dtor(PaletteAnim *paletteAnim, int flag);
void PaletteAnim_Restore(PaletteAnim *paletteAnim);
void PaletteAnim_SetParams(PaletteAnim *paletteAnim, unsigned char row, unsigned char start, unsigned char backwards, unsigned char count, float speed);
void PaletteAnim_SetTexture(PaletteAnim *paletteAnim, Texture *texture);
void PaletteAnim_Update(PaletteAnim *paletteAnim);
#ifdef __cplusplus
}
#endif

#endif
