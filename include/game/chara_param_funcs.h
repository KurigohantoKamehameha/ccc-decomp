#ifndef GAME_CHARA_PARAM_FUNCS_H
#define GAME_CHARA_PARAM_FUNCS_H

#include "game/addr.h"

typedef struct CharaParamView CharaParamView;

#ifdef __cplusplus
extern "C" {
#endif
Addr CharaParam_FindIndex(int id);
int CharaParam_GetId(int id);
void CharaParam_SetLevel(int level, Addr servantParam, CharaParamView *s);
#ifdef __cplusplus
}
#endif

#endif
