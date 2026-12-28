#ifndef GAME_SPEED_ANIM_FUNCS_H
#define GAME_SPEED_ANIM_FUNCS_H

typedef struct SpeedKeyAnim SpeedKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int keys);
void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *out, void *keys, unsigned char stride, void *key, float ratio);
void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int keys);
#ifdef __cplusplus
}
#endif

#endif
