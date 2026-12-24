#ifndef GAME_MOTION_SET_FUNCS_H
#define GAME_MOTION_SET_FUNCS_H

struct Model;
struct MotionSet;

extern "C" {
void MotionSet_Delete(MotionSet *motionSet);
float MotionSet_GetLength(MotionSet *motionSet, int idx, int id);
MotionSet *MotionSet_New(Model *owner, int n, unsigned char pooled);
void MotionSet_Play(int a, int b, int c, int d, int e, float arg5);
int MotionSet_PlayFrom(MotionSet *motionSet, MotionSet *tbl, int idx, int id, int unused4, int flag5, float f12);
void MotionSet_PlayRange(MotionSet *motionSet, int b, int c, int d, int e, int f, float arg6, float arg7, float arg8, float arg9);
int MotionSet_PlayRangeFrom(MotionSet *motionSet, MotionSet *tbl, int idx, int id, int unused4, int flag5, int flag6, float f12, float f13, float f14, float f15);
void MotionSet_SetPak(MotionSet *motionSet, int i, int v);
void MotionSet_SetUvAnims(MotionSet *motionSet, int v);
void MotionSet_Update(MotionSet *motionSet, int on);
}

#endif
