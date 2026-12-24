#ifndef GAME_EMITTER_POS_ANIM_FUNCS_H
#define GAME_EMITTER_POS_ANIM_FUNCS_H

typedef struct PosKeyAnim PosKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterPosAnim_Init(PosKeyAnim *posKeyAnim, int k);
void EmitterPosAnim_Interpolate(PosKeyAnim *posKeyAnim, void *o, void *q, unsigned char m, void *c, float f);
void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, int k);
#ifdef __cplusplus
}
#endif

#endif
