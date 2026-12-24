#ifndef GAME_BONE_FUNCS_H
#define GAME_BONE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
unsigned int Bone_GetPosition(unsigned int *param_1, unsigned int param_2, unsigned int param_3, int arg3);
float *Bone_GetRotation(int *p, float *out, int a);
int Bone_LoadPosition(int p0, int p1, int p2);
unsigned int Bone_LoadPositionOrZero(void *param_1, int param_2, int param_3);
int Bone_LoadRotation(void *p0, int p1, int p2);
#ifdef __cplusplus
}
#endif

#endif
