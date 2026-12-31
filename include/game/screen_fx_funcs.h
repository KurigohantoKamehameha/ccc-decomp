#ifndef GAME_SCREEN_FX_FUNCS_H
#define GAME_SCREEN_FX_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Rect Rect;
typedef struct ScreenBuffers ScreenBuffers;

#ifdef __cplusplus
extern "C" {
#endif
void ScreenFx_Begin(ScreenBuffers *screenBuffers);
void ScreenFx_BlurInto(void *dst, int stride, int src, int srcWidth, int offsetX, int offsetY);
ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *screenBuffers);
void ScreenFx_DrawBloom(ScreenBuffers *screenBuffers, unsigned int threshold, unsigned int passes, int intensity);
void ScreenFx_DrawRect(Addr buffer, int bufferWidth, int srcOffset, int size, Rect *dst, Rect *src);
void ScreenFx_DrawShifted(ScreenBuffers *screenBuffers, int dx, int dy);
void ScreenFx_DrawToBuffer(void *buffer, int bufferWidth, Addr srcOffset, int size, int x, int y);
void ScreenFx_DrawWave(void);
void ScreenFx_DrawZoom(ScreenBuffers *screenBuffers, int alpha, float scale);
void ScreenFx_End(ScreenBuffers *screenBuffers);
Addr ScreenFx_GetBarModePtr(void);
Addr ScreenFx_GetScriptVar14Ptr(void);
Addr ScreenFx_GetScriptVar15Ptr(void);
int ScreenFx_IsFadeDone(void);
int ScreenFx_IsFieldFadeDone(void);
void ScreenFx_Reset(void);
void ScreenFx_SaveOrRestore(int mode);
void ScreenFx_SetFilterOn(bool enabled);
void ScreenFx_Smooth(Addr addr, int size, int count);
void ScreenFx_StartFade(int a, int b, int c, int d);
void ScreenFx_StartFieldFade(int a, int b, int c);
void ScreenFx_Stop(void);
#ifdef __cplusplus
}
#endif

#endif
