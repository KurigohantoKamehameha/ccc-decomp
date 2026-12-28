#ifndef GAME_PALETTE256X16_FUNCS_H
#define GAME_PALETTE256X16_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *Palette256x16_Ctor(void *palette);
void Palette256x16_Dtor(void *palette, int flag);
#ifdef __cplusplus
}
#endif

#endif
