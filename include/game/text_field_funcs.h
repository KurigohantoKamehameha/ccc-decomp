#ifndef GAME_TEXT_FIELD_FUNCS_H
#define GAME_TEXT_FIELD_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
unsigned int TextField_CalcHeight(Addr text, unsigned int wrap);
#ifdef __cplusplus
}
#endif

#endif
