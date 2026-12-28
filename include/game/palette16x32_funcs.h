#ifndef GAME_PALETTE16X32_FUNCS_H
#define GAME_PALETTE16X32_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *Palette16x32_Ctor(void *palette);
void Palette16x32_Dtor(void *palette, int flag);
#ifdef __cplusplus
}
#endif

#endif
