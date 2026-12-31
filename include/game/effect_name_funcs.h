#ifndef GAME_EFFECT_NAME_FUNCS_H
#define GAME_EFFECT_NAME_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void *EffectName_FindPrefix(Addr id);
char *EffectName_FromId(Addr id);
#ifdef __cplusplus
}
#endif

#endif
