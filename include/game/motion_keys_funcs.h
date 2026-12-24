#ifndef GAME_MOTION_KEYS_FUNCS_H
#define GAME_MOTION_KEYS_FUNCS_H

struct MotionKeys;

extern "C" {
MotionKeys *MotionKeys_Ctor(MotionKeys *motionKeys);
void MotionKeys_Dtor(MotionKeys *motionKeys, int p1);
}

#endif
