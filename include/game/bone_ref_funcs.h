#ifndef GAME_BONE_REF_FUNCS_H
#define GAME_BONE_REF_FUNCS_H

#include "game/ref.h"

typedef struct Model Model;
#ifdef __cplusplus
extern "C" {
#endif
int BoneRef_IsValid(REF(Model) *bone);
#ifdef __cplusplus
}
#endif

#endif
