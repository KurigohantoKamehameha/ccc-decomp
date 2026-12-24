#ifndef GAME_EFFECT_TRACK_FUNCS_H
#define GAME_EFFECT_TRACK_FUNCS_H

struct Effect;
struct EffectTrack;

extern "C" {
void EffectTrack_Clear(EffectTrack *effectTrack);
void EffectTrack_CreateEmitters(EffectTrack *effectTrack, int a);
void EffectTrack_Draw(EffectTrack *effectTrack, Effect *p);
void EffectTrack_FreeEmitter(EffectTrack *effectTrack, int idx);
float EffectTrack_GetMaxLife(void *arg0);
void EffectTrack_Setup(EffectTrack *effectTrack, int base, unsigned short *p);
void EffectTrack_UpdateEmitters(EffectTrack *effectTrack, float t);
}

#endif
