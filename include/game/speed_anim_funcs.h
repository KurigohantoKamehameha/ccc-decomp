#ifndef GAME_SPEED_ANIM_FUNCS_H
#define GAME_SPEED_ANIM_FUNCS_H

struct SpeedKeyAnim;

extern "C" {
void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int k);
void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *o, void *q, unsigned char m, void *c, float f);
void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int k);
}

#endif
