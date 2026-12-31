#ifndef GAME_GFX_CMD_FUNCS_H
#define GAME_GFX_CMD_FUNCS_H

#include "game/addr.h"

typedef struct GfxCircleCmd GfxCircleCmd;
typedef struct GfxCmd GfxCmd;
typedef struct GfxPolyCmd GfxPolyCmd;
typedef struct GfxRectCmd GfxRectCmd;
typedef struct GfxRingCmd GfxRingCmd;
typedef struct GfxSpriteCmd GfxSpriteCmd;
typedef struct GfxTiledImageCmd GfxTiledImageCmd;
typedef struct Rect Rect;

#ifdef __cplusplus
extern "C" {
#endif
void GfxCmd_BeginState(void);
void GfxCmd_FlushBack(int arg0, int arg1, int arg2, int arg3);
void GfxCmd_FlushFront(void);
void GfxCmd_FlushStub(void);
int GfxCmd_Init(int bufferSize, int layerCount, int priorityCount);
void *GfxCmd_New(int size);
int GfxCmd_Push(GfxCmd *gfxCmd, Addr layer, Addr priority);
int GfxCmd_PushCallback(Addr value, int layer, int priority);
int GfxCmd_PushRecolor(int value, int layer, int priority);
int GfxCmd_PushScissor(float dx, float dy, Rect *rect, Addr layer, Addr priority);
int GfxCmd_PushSprite(float centerX, float centerY, float scaleX, float scaleY, float rotation, int color, int blend, int flip, int texture, int layer, int priority);
void GfxCmd_ResetLists(void);
int GfxCmd_RunCallback(void *callback);
int GfxCmd_RunCircle(GfxCircleCmd *gfxCircleCmd);
void GfxCmd_RunLayer(int layer, int back);
int GfxCmd_RunLine(void *cmd);
int GfxCmd_RunPoly(GfxPolyCmd *gfxPolyCmd);
int GfxCmd_RunRecolor(GfxCmd *gfxCmd);
int GfxCmd_RunRectOutline(void *cmd);
int GfxCmd_RunRing(GfxRingCmd *gfxRingCmd);
int GfxCmd_RunScissor(GfxRectCmd *gfxRectCmd);
int GfxCmd_RunSprite(GfxSpriteCmd *gfxSpriteCmd);
int GfxCmd_RunTiledImage(GfxTiledImageCmd *cmd);
int GfxCmd_RunTriangle(GfxPolyCmd *gfxPolyCmd);
int GfxCmd_RunType12Stub(void);
int GfxCmd_RunType9Stub(void);
#ifdef __cplusplus
}
#endif

#endif
