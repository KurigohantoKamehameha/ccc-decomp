#ifndef GAME_EFFECT_SCREEN_FUNCS_H
#define GAME_EFFECT_SCREEN_FUNCS_H

typedef struct Vec3 Vec3;
typedef struct ZoomBlur ZoomBlur;

#ifdef __cplusplus
extern "C" {
#endif
void EffectScreen_CopyToWork(int a0);
void EffectScreen_DrawDistortion(Vec3 pp, Vec3 ps, int col, int arg3);
void EffectScreen_DrawKind9(void *s);
void EffectScreen_DrawNoise(unsigned char alpha);
void EffectScreen_DrawZoomBlur(ZoomBlur *zoomBlur);
char *EffectScreen_GetDrawBuffer(void);
char *EffectScreen_GetShownBuffer(void);
int EffectScreen_Init(void);
void EffectScreen_SetDrawTexture(int p0, int p1, int p2);
void EffectScreen_SetShownTexture(int p0, int p1, int p2);
void EffectScreen_SetWorkBuffer(int x);
void EffectScreen_SetWorkTexture(unsigned int param_1, unsigned int param_2);
void EffectScreen_UseDrawBuffer(void);
void EffectScreen_UseShownBuffer(void);
#ifdef __cplusplus
}
#endif

#endif
