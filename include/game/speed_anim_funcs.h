#ifndef GAME_SPEED_ANIM_FUNCS_H
#define GAME_SPEED_ANIM_FUNCS_H

typedef struct SpeedKeyAnim SpeedKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int k);
void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *o, void *q, unsigned char m, void *c, float f);
void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int k);
#ifdef __cplusplus
}
#endif

#endif
