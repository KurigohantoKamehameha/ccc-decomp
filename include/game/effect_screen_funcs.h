#ifndef GAME_EFFECT_SCREEN_FUNCS_H
#define GAME_EFFECT_SCREEN_FUNCS_H

#include "game/addr.h"

typedef struct Vec3 Vec3;
typedef struct ZoomBlur ZoomBlur;

#ifdef __cplusplus
extern "C" {
#endif
void EffectScreen_CopyToWork(int color);
void EffectScreen_DrawDistortion(Vec3 origin, Vec3 scale, int color, int arg3);
void EffectScreen_DrawKind9(void *arg);
void EffectScreen_DrawNoise(unsigned char alpha);
void EffectScreen_DrawZoomBlur(ZoomBlur *zoomBlur);
char *EffectScreen_GetDrawBuffer(void);
char *EffectScreen_GetShownBuffer(void);
Addr EffectScreen_Init(void);
void EffectScreen_SetDrawTexture(int width, int height, int stride);
void EffectScreen_SetShownTexture(int width, int height, int stride);
void EffectScreen_SetWorkBuffer(Addr buffer);
void EffectScreen_SetWorkTexture(unsigned int width, unsigned int height);
void EffectScreen_UseDrawBuffer(void);
void EffectScreen_UseShownBuffer(void);
#ifdef __cplusplus
}
#endif

#endif
