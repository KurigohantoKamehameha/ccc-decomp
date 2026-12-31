#ifndef GAME_GFX_FUNCS_H
#define GAME_GFX_FUNCS_H

#include "game/addr.h"

typedef struct GfxLight GfxLight;
typedef struct Mat4 Mat4;
typedef struct TexColorVertex TexColorVertex;
typedef struct TexRef TexRef;
typedef struct Vec3 Vec3;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void Gfx_BindTexture(TexRef *texRef, int mode, int arg2);
void Gfx_ClearLostFrames(void);
void Gfx_ClearRecolorMode(void);
void Gfx_CountLostFrames(void);
int Gfx_DrawCircle(float centerX, float centerY, float scaleX, float scaleY, float radius, int segments, int color, int blend, int texture, int layer, int priority);
int Gfx_DrawCircleGradient(float centerX, float centerY, float scaleX, float scaleY, float radius, int segments, int centerColor, int edgeColor, int blend, int texture, int layer, int priority);
void Gfx_DrawDisc(void *matrix, Vec3 *center, int segments, unsigned int centerCol, unsigned int edgeCol, float radius);
int Gfx_DrawPoly(TexColorVertex *src, float dx, float dy, Addr blend, int flip, int texture, int layer, int priority);
int Gfx_DrawRing(float centerX, float centerY, float scaleX, float scaleY, float radius, float radius2, int segments, int color, int blend, int texture, int layer, int priority);
int Gfx_DrawRingGradient(float centerX, float centerY, float scaleX, float scaleY, float radius, float radius2, int segments, int color, int color2, int blend, int texture, int layer, int priority);
int Gfx_DrawSprite(float x, float y, float scaleX, float scaleY, float rotation, int color, int blend, int flip, int tex, int layer, int priority);
int Gfx_DrawTiledImage(float x, float y, TexColorVertex *src, int blend, int flip, int id, int layer, int priority);
int Gfx_DrawTriangle(float dx, float dy, TexColorVertex *src, int blend, int flip, int texture, int layer, int priority);
void Gfx_EnableLight(unsigned char index, unsigned char enable);
void Gfx_FinishList(void);
void Gfx_FlipQuad(TexColorVertex *texColorVertex, int mode);
void Gfx_FlushDisplayLists(void);
int Gfx_GetLostFrames(void);
void Gfx_Init(void);
void Gfx_InitMatrixStack(void);
void Gfx_OnVblank(void);
void Gfx_PopMatrix(void);
void Gfx_PushMatrix(Mat4 *matrix);
void Gfx_PushScissorRect(float dx, float dy, float height, float width, Addr layer, Addr priority);
void Gfx_PushScreenScissor(void *layer, void *priority);
void Gfx_RecolorClut(void *tex, int mode, void *dst, void *src);
void Gfx_ResetState(void);
void Gfx_RotatePoint(float *x, float *y, float angle);
void Gfx_SetClearValues(int color, int depth, int stencil);
void Gfx_SetLight(GfxLight *gfxLight);
void Gfx_SetLinearFilter(void);
void Gfx_SetNearestFilter(void);
void Gfx_SetPerspective(float fov, float width, float height, float zNear, float zFar);
void Gfx_SetProjectionMatrix(const float *matrix);
void Gfx_SetRecolorFill(void);
void Gfx_SetRecolorSepia(void);
void Gfx_SetRecolorGray(void);
void Gfx_SetViewMatrix(const float *matrix);
void Gfx_SetWorldMatrix(const void *matrix);
void Gfx_StartList(void);
void Gfx_SwapBuffers(void);
void *Gfx_UseTexture(unsigned int id);
void Gfx_WaitVblank(int frames);
#ifdef __cplusplus
}
#endif

#endif
