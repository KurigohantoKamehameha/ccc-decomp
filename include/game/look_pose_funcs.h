#ifndef GAME_LOOK_POSE_FUNCS_H
#define GAME_LOOK_POSE_FUNCS_H

typedef struct LookPose LookPose;
typedef struct Mat4 Mat4;

#ifdef __cplusplus
extern "C" {
#endif
LookPose *LookPose_Ctor(LookPose *state);
void LookPose_Dtor(void *p, int flag);
int LookPose_Set(LookPose *pose, int p1, int p2, int p3);
#ifdef __cplusplus
bool LookPose_Update(LookPose *pose, Mat4 *a, Mat4 *b, Mat4 *c, int id, unsigned char force);
}
#endif

#endif
