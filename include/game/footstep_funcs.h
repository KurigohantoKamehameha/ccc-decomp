#ifndef GAME_FOOTSTEP_FUNCS_H
#define GAME_FOOTSTEP_FUNCS_H

typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
int Footstep_GetEffectId(void);
void Footstep_PlaySe(void *self, int kind, int ground, const Vec3WA *pos);
#ifdef __cplusplus
}
#endif

#endif
