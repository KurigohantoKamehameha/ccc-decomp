#ifndef GAME_MOTION_KEYS_FUNCS_H
#define GAME_MOTION_KEYS_FUNCS_H

typedef struct MotionKeys MotionKeys;

#ifdef __cplusplus
extern "C" {
#endif
MotionKeys *MotionKeys_Ctor(MotionKeys *motionKeys);
void MotionKeys_Dtor(MotionKeys *motionKeys, int flags);
#ifdef __cplusplus
}
#endif

#endif
