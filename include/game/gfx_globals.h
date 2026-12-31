#ifndef GAME_GFX_GLOBALS_H
#define GAME_GFX_GLOBALS_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct GfxCmdList GfxCmdList;
typedef struct Mat4 Mat4;

#ifdef __cplusplus
extern "C" {
#endif
extern float g_FarPlane;
extern REF(GfxCmdList) g_GfxBackLists;
extern int g_GfxLayerCount;
extern REF(GfxCmdList) g_GfxLists;
extern int g_GfxPriorityCount;
extern char g_GuDisplayList[];
extern int g_LostFrames;
extern Mat4 g_MatrixStack[];
extern REF(Mat4) g_MatrixStackTop;
extern char g_OverlayDrawBuffer[];
extern float g_ProjectionMatrix[16];
extern int g_RecolorMode;
extern char g_ViewMatrix[];
extern float g_NearPlane;
#ifdef __cplusplus
}
#endif

#endif
