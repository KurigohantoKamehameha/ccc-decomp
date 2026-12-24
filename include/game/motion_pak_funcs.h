#ifndef GAME_MOTION_PAK_FUNCS_H
#define GAME_MOTION_PAK_FUNCS_H

struct MotionPak;

extern "C" {
MotionPak *MotionPak_AddRef(MotionPak *motionPak);
int MotionPak_ArrayNew(int p0);
void MotionPak_Release(MotionPak *motionPak);
void MotionPak_Relocate(MotionPak *motionPak);
}

#endif
