#ifndef GAME_SCREEN_FX_FUNCS_H
#define GAME_SCREEN_FX_FUNCS_H

struct Rect;
struct ScreenBuffers;

extern "C" {
void ScreenFx_Begin(ScreenBuffers *screenBuffers);
void ScreenFx_BlurInto(void *dst, int stride, int src, int sw, int ox, int oy);
ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *screenBuffers);
void ScreenFx_DrawBloom(ScreenBuffers *screenBuffers, unsigned int param_2, unsigned int param_3, int param_4);
void ScreenFx_DrawRect(int buf, int bw, int off, int size, Rect *dst, Rect *src);
void ScreenFx_DrawShifted(ScreenBuffers *screenBuffers, int dx, int dy);
void ScreenFx_DrawToBuffer(void *buf, int bw, int off, int size, int x, int y);
void ScreenFx_DrawWave(int a, int b, int c, int d);
void ScreenFx_DrawZoom(ScreenBuffers *screenBuffers, int alpha, float scale);
void ScreenFx_End(ScreenBuffers *screenBuffers);
int ScreenFx_GetBarModePtr(int a, int b, int c, int d);
int ScreenFx_GetScriptVar14Ptr(int a, int b, int c, int d);
int ScreenFx_GetScriptVar15Ptr(int a, int b, int c, int d);
int ScreenFx_IsFadeDone(int a, int b, int c, int d);
int ScreenFx_IsFieldFadeDone(int a, int b, int c, int d);
void ScreenFx_Reset(int a, int b, int c, int d);
void ScreenFx_SaveOrRestore(int p0);
void ScreenFx_SetFilterOn(int p0);
void ScreenFx_Smooth(int addr, int size, int count);
int ScreenFx_StartFade(int a, int b, int c, int d);
int ScreenFx_StartFieldFade(int a, int b, int c, int d);
void ScreenFx_Stop(void);
}

#endif
