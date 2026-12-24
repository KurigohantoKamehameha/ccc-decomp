#ifndef GAME_LOOK_POSE_FUNCS_H
#define GAME_LOOK_POSE_FUNCS_H

struct LookPose;
struct Mat4;

extern "C" {
LookPose *LookPose_Ctor(LookPose *state);
void LookPose_Dtor(void *p, int flag);
int LookPose_Set(LookPose *pose, int p1, int p2, int p3);
bool LookPose_Update(LookPose *pose, Mat4 *a, Mat4 *b, Mat4 *c, int id, unsigned char force);
}

#endif
