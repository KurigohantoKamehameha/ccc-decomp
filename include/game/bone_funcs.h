#ifndef GAME_BONE_FUNCS_H
#define GAME_BONE_FUNCS_H

#include "game/addr.h"

typedef struct Vec4 Vec4;
typedef struct Model Model;
#ifdef __cplusplus
extern "C" {
#endif
Vec4 *Bone_GetPosition(Model **bone, Vec4 *out, int id, Addr unused);
float *Bone_GetRotation(Model **bone, float *out, int id);
int Bone_LoadPosition(Vec4 *out, Model **bone, int id);
unsigned int Bone_LoadPositionOrZero(Vec4 *out, Model **bone, int id);
int Bone_LoadRotation(float *out, Model **bone, int id);
#ifdef __cplusplus
}
#endif

#endif
