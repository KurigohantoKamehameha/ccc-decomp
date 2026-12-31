#ifndef GAME_EFFECT_TRACK_FUNCS_H
#define GAME_EFFECT_TRACK_FUNCS_H

#include "game/addr.h"

typedef struct Effect Effect;
typedef struct EffectTrack EffectTrack;
typedef struct EffectTrackView EffectTrackView;

#ifdef __cplusplus
extern "C" {
#endif
void EffectTrack_Clear(EffectTrack *effectTrack);
void EffectTrack_CreateEmitters(EffectTrack *effectTrack, Addr data);
void EffectTrack_Draw(EffectTrack *effectTrack, Effect *effect);
void EffectTrack_FreeEmitter(EffectTrack *effectTrack, int idx);
float EffectTrack_GetMaxLife(void *track);
void EffectTrack_Setup(EffectTrack *effectTrack, Addr base, unsigned short *entry);
int EffectTrack_Update(EffectTrackView *effectTrack, unsigned int frame, Addr data, float dt);
void EffectTrack_UpdateEmitters(EffectTrack *effectTrack, float dt);
#ifdef __cplusplus
}
#endif

#endif
