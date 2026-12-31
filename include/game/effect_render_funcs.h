#ifndef GAME_EFFECT_RENDER_FUNCS_H
#define GAME_EFFECT_RENDER_FUNCS_H

#include "game/addr.h"

typedef struct Particle Particle;

#ifdef __cplusplus
extern "C" {
#endif
void EffectRender_Begin(void);
void EffectRender_Begin2D(void);
void EffectRender_Begin3D(void);
void EffectRender_BeginStub(void);
void EffectRender_ClearTexture(void);
void EffectRender_End(void);
void *EffectRender_GetContext(void);
void EffectRender_ResetColor(void);
Addr EffectRender_ResetDepth(void);
void EffectRender_ResetState(void);
void EffectRender_ResetTexCount(void);
void EffectRender_SetDepthTest(Particle *particle, unsigned int depthTest);
void EffectRender_SetProjection(int onScreen);
#ifdef __cplusplus
}
#endif

#endif
