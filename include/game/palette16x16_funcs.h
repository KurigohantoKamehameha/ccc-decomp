#ifndef GAME_PALETTE16X16_FUNCS_H
#define GAME_PALETTE16X16_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *Palette16x16_Ctor(void *palette);
void Palette16x16_Dtor(void *palette, int flag);
#ifdef __cplusplus
}
#endif

#endif
