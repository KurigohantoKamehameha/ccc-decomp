#ifndef GAME_MOTION_SET_FUNCS_H
#define GAME_MOTION_SET_FUNCS_H

typedef struct Model Model;
typedef struct MotionSet MotionSet;

#ifdef __cplusplus
extern "C" {
#endif
void MotionSet_Delete(MotionSet *motionSet);
float MotionSet_GetLength(MotionSet *motionSet, int idx, int id);
MotionSet *MotionSet_New(Model *owner, int count, unsigned char pooled);
void MotionSet_Play(int motionSet, int idx, int id, int unused4, int useBoneOffsets, float startTime);
int MotionSet_PlayFrom(MotionSet *motionSet, MotionSet *table, int idx, int id, int unused4, int useBoneOffsets, float startTime);
void MotionSet_PlayRange(MotionSet *motionSet, int idx, int id, int unused4, int loop, int useBoneOffsets, float start, float last, float speed, float blend);
int MotionSet_PlayRangeFrom(MotionSet *motionSet, MotionSet *table, int idx, int id, int unused4, int loop, int useBoneOffsets, float start, float last, float speed, float blend);
void MotionSet_SetPak(MotionSet *motionSet, int i, int pak);
void MotionSet_SetUvAnims(MotionSet *motionSet, int uvAnims);
void MotionSet_Update(MotionSet *motionSet, int advanceOnly);
#ifdef __cplusplus
}
#endif

#endif
