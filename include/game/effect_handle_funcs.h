#ifndef GAME_EFFECT_HANDLE_FUNCS_H
#define GAME_EFFECT_HANDLE_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void EffectHandle_Free(Addr handle);
Addr EffectHandle_New(void);
#ifdef __cplusplus
}
#endif

#endif
