#ifndef GAME_PALETTE256X32_FUNCS_H
#define GAME_PALETTE256X32_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *Palette256x32_Ctor(void *palette);
void Palette256x32_Dtor(void *palette, int flag);
#ifdef __cplusplus
}
#endif

#endif
