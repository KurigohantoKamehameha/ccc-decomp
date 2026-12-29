#ifndef GAME_LOOK_POSE_FUNCS_H
#define GAME_LOOK_POSE_FUNCS_H

#include "game/bool.h"

typedef struct LookPose LookPose;
typedef struct Mat4 Mat4;

#ifdef __cplusplus
extern "C" {
#endif
LookPose *LookPose_Ctor(LookPose *pose);
void LookPose_Dtor(LookPose *pose, int flags);
void LookPose_Set(LookPose *pose, const Mat4 *first, const Mat4 *second, const Mat4 *third);
#ifdef __cplusplus
bool LookPose_Update(
    LookPose *pose, const Mat4 *first, const Mat4 *second, const Mat4 *third, int id, unsigned char force);
}
#endif

#endif
