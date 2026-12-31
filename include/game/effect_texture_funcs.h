#ifndef GAME_EFFECT_TEXTURE_FUNCS_H
#define GAME_EFFECT_TEXTURE_FUNCS_H

#include "game/addr.h"

typedef struct EffectTexture EffectTexture;
typedef struct Texture Texture;

#ifdef __cplusplus
extern "C" {
#endif
void EffectTexture_Bind(EffectTexture *effectTexture, signed char arg1);
void EffectTexture_ClearCurrent(void);
void EffectTexture_Delete(Addr effectTexture);
signed char EffectTexture_GetId(EffectTexture *effectTexture);
void EffectTexture_GetSize(EffectTexture *effectTexture, int *outWidth, int *outHeight);
void *EffectTexture_New(Addr a, signed char id, Texture *texture);
#ifdef __cplusplus
}
#endif

#endif
