#ifndef GAME_EFFECT_TRACK_FUNCS_H
#define GAME_EFFECT_TRACK_FUNCS_H

typedef struct Effect Effect;
typedef struct EffectTrack EffectTrack;
typedef struct EffectTrackView EffectTrackView;

#ifdef __cplusplus
extern "C" {
#endif
void EffectTrack_Clear(EffectTrack *effectTrack);
void EffectTrack_CreateEmitters(EffectTrack *effectTrack, int a);
void EffectTrack_Draw(EffectTrack *effectTrack, Effect *p);
void EffectTrack_FreeEmitter(EffectTrack *effectTrack, int idx);
float EffectTrack_GetMaxLife(void *arg0);
void EffectTrack_Setup(EffectTrack *effectTrack, int base, unsigned short *p);
int EffectTrack_Update(EffectTrackView *effectTrack, unsigned int a1, int v, float c);
void EffectTrack_UpdateEmitters(EffectTrack *effectTrack, float t);
#ifdef __cplusplus
}
#endif

#endif
