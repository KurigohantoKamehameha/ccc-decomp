#ifndef GAME_EFFECT_TEXTURE_FUNCS_H
#define GAME_EFFECT_TEXTURE_FUNCS_H

typedef struct EffectTexture EffectTexture;
typedef struct Texture Texture;

#ifdef __cplusplus
extern "C" {
#endif
void EffectTexture_Bind(EffectTexture *effectTexture, signed char arg1);
int EffectTexture_ClearCurrent(int arg0, int arg1, int arg2, int arg3);
void EffectTexture_Delete(int p0);
signed char EffectTexture_GetId(EffectTexture *effectTexture);
void EffectTexture_GetSize(EffectTexture *effectTexture, int *p1, int *p2);
void *EffectTexture_New(int a, signed char b, Texture *t0);
#ifdef __cplusplus
}
#endif

#endif
