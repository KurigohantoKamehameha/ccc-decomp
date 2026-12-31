#ifndef GAME_MASTER_PARAM_FUNCS_H
#define GAME_MASTER_PARAM_FUNCS_H

#include "game/addr.h"

typedef struct MasterParam MasterParam;
typedef struct State State;

#ifdef __cplusplus
extern "C" {
#endif
void MasterParam_CalcMaxMp(State *s, int unusedMode);
int MasterParam_Copy(MasterParam *param, Addr index);
#ifdef __cplusplus
}
#endif

#endif
