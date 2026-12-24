#ifndef GAME_FOOTSTEP_FUNCS_H
#define GAME_FOOTSTEP_FUNCS_H

struct Vec3WA;

extern "C" {
int Footstep_GetEffectId(void);
void Footstep_PlaySe(void *self, int k, int mask, const Vec3WA *pos);
}

#endif
