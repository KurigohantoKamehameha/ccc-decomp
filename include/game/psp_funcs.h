#ifndef GAME_PSP_FUNCS_H
#define GAME_PSP_FUNCS_H

#include "game/addr.h"

typedef struct EffectParam {
    int mask;
    int type;
    int delay;
    int feedback;
    int volLeft;
    int volRight;
    int dry;
    int wet;
} EffectParam;
typedef struct TexColorVertex TexColorVertex;
typedef struct Tone {
    unsigned char volL;
    unsigned char panL;
    unsigned char volR;
    unsigned char panR;
    int f4;
} Tone;

#ifdef __cplusplus
extern "C" {
#endif
void *sceGeEdramGetAddr(void);
int sceGuAlphaFunc(int, int, int);
void sceGuAmbient(int *);
void sceGuAmbientColor(unsigned int);
void sceGuBlendFunc(int, int src, int dst, int srcfix, int dstfix);
void sceGuBoneMatrix(unsigned int, const float *);
void sceGuCallList(const void *);
void sceGuCallMode(int);
void sceGuClear(int);
void sceGuClearColor(int);
void sceGuClearDepth(int);
void sceGuClearStencil(int);
void sceGuClutLoad(int, const void *);
void sceGuClutMode(int, int, int, int);
void sceGuColor(int color);
void sceGuColorFunc(int, int, int);
int sceGuColorMaterial(int);
void sceGuCopyImage(int, int, int, int, int, int, void *, int, int, int, void *);
void sceGuDepthBuffer(void *, int);
void sceGuDepthFunc(int);
void sceGuDepthMask(int);
void sceGuDepthRange(int, int);
void sceGuDisable(int);
void sceGuDispBuffer(int, int, void *, int);
void sceGuDisplay(int);
void sceGuDrawArray(int prim, void *vtype, int count, const void *idx, const void *verts);
void sceGuDrawArrayN(int, void *, int, int, const void *, const void *);
void sceGuDrawBuffer(int, void *, int);
void sceGuDrawBufferList(void *, int *, int);
void sceGuDrawSprite(int, int, int, int, int, int, int);
void sceGuEnable(int);
void sceGuFinish(void);
void sceGuFog(float, float, unsigned int);
int sceGuFrontFace(int);
void *sceGuGetAllStatus(void);
TexColorVertex *sceGuGetMemory(int);
void sceGuInit(void);
void sceGuLight(int, int, int, int *);
void sceGuLightColor(int, int, int);
void sceGuLogicalOp(int);
void sceGuMaterial(int, int);
void sceGuModelColor(int, int, int, int);
void sceGuOffset(int, int);
void sceGuScissor(int, int, int, int);
void sceGuSetAllStatus(void *);
void sceGuSetDither(const int *matrix);
void sceGuSetMatrix(int, const void *);
void sceGuSetStatus(int state, int);
void sceGuShadeModel(int);
void sceGuSpriteMode(int, int, int, int);
void sceGuStart(int, void *, int);
void sceGuStencilFunc(int, int, int);
void sceGuSwapBuffers(void);
void sceGuSync(int, int);
void sceGuTexFilter(int, int);
void sceGuTexFlush(void);
void sceGuTexFunc(int, int);
void sceGuTexImage(int, int, int, int, const void *);
void sceGuTexMapMode(int, int, int);
void sceGuTexMode(int, int, int, int);
void sceGuTexOffset(float, float);
void sceGuTexProjMapMode(int);
void sceGuTexScale(float, float);
void sceGuTexSync(void);
void sceGuTexWrap(Addr, Addr);
void sceGuViewport(int, int, int, int);
int sceSsBindSoundData(Addr, Addr, Addr);
int sceSsNoteOff(int, int, int);
int sceSsNoteOnByTone(int, int, int, int, Tone *);
int sceSsSetEffectParam(EffectParam *);
void sceSsVoiceAllKeyOff(void);
int sceSsVoiceGetStatus(int);
int sceWaveExit(void);
int sceWaveInit(void);
void sceKernelDcacheWritebackRange(const void *, unsigned int);
#ifdef __cplusplus
}
#endif

#endif
