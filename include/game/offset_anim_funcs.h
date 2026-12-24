#ifndef GAME_OFFSET_ANIM_FUNCS_H
#define GAME_OFFSET_ANIM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void OffsetAnim_Init(void *oArg, int k);
void OffsetAnim_Interpolate(void *p, float *o, void *q, unsigned char m, void *c, float f);
void OffsetAnim_Update(void *o, int k);
#ifdef __cplusplus
}
#endif

#endif
