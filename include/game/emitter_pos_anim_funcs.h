#ifndef GAME_EMITTER_POS_ANIM_FUNCS_H
#define GAME_EMITTER_POS_ANIM_FUNCS_H

struct PosKeyAnim;

extern "C" {
void EmitterPosAnim_Init(PosKeyAnim *posKeyAnim, int k);
void EmitterPosAnim_Interpolate(PosKeyAnim *posKeyAnim, void *o, void *q, unsigned char m, void *c, float f);
void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, int k);
}

#endif
