#ifndef GAME_MOTION_PAK_FUNCS_H
#define GAME_MOTION_PAK_FUNCS_H

typedef struct MotionPak MotionPak;

#ifdef __cplusplus
extern "C" {
#endif
MotionPak *MotionPak_AddRef(MotionPak *motionPak);
int MotionPak_ArrayNew(int p0);
MotionPak *MotionPak_Load(const char *name, unsigned char pooled);
void MotionPak_Release(MotionPak *motionPak);
void MotionPak_Relocate(MotionPak *motionPak);
#ifdef __cplusplus
}
#endif

#endif
