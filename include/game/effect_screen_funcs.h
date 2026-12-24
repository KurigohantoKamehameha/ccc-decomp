#ifndef GAME_EFFECT_SCREEN_FUNCS_H
#define GAME_EFFECT_SCREEN_FUNCS_H

struct ZoomBlur;

extern "C" {
void EffectScreen_CopyToWork(int a0);
void EffectScreen_DrawKind9(void *s);
void EffectScreen_DrawNoise(unsigned char alpha);
void EffectScreen_DrawZoomBlur(ZoomBlur *zoomBlur);
char *EffectScreen_GetDrawBuffer(void);
char *EffectScreen_GetShownBuffer(void);
int EffectScreen_Init(void);
int EffectScreen_SetDrawTexture(int p0, int p1, int p2);
int EffectScreen_SetShownTexture(int p0, int p1, int p2);
void EffectScreen_SetWorkBuffer(int x);
void EffectScreen_SetWorkTexture(unsigned int param_1, unsigned int param_2);
int EffectScreen_UseDrawBuffer(void);
int EffectScreen_UseShownBuffer(void);
}

#endif
