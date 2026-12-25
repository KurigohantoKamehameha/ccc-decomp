#ifndef GAME_GFX_CMD_FUNCS_H
#define GAME_GFX_CMD_FUNCS_H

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
int GfxCmd_Init(int a0, int a1, int a2);
void *GfxCmd_New(int size);
int GfxCmd_Push(GfxCmd *gfxCmd, int layer, int pri);
int GfxCmd_PushCallback(int v, int layer, int pri);
int GfxCmd_PushRecolor(int v, int layer, int pri);
int GfxCmd_PushScissor(Rect *rect, int layer, int pri, float dx, float dy);
int GfxCmd_PushSprite(int a, int b, int c, int d, int layer, int pri, float x0, float y0, float x1, float y1, float x2);
void GfxCmd_ResetLists(void);
int GfxCmd_RunCallback(void *cArg);
int GfxCmd_RunCircle(GfxCircleCmd *gfxCircleCmd);
void GfxCmd_RunLayer(int idx, int alt);
int GfxCmd_RunLine(void *oArg);
int GfxCmd_RunPoly(GfxPolyCmd *gfxPolyCmd);
int GfxCmd_RunRecolor(GfxCmd *gfxCmd);
int GfxCmd_RunRectOutline(void *oArg);
int GfxCmd_RunRing(GfxRingCmd *gfxRingCmd);
int GfxCmd_RunScissor(GfxRectCmd *gfxRectCmd);
int GfxCmd_RunSprite(GfxSpriteCmd *gfxSpriteCmd);
int GfxCmd_RunTiledImage(GfxTiledImageCmd *s);
int GfxCmd_RunTriangle(GfxPolyCmd *gfxPolyCmd);
int GfxCmd_RunType12Stub(void);
int GfxCmd_RunType9Stub(void);
#ifdef __cplusplus
}
#endif

#endif
