#ifndef GAME_EFFECT_RENDER_FUNCS_H
#define GAME_EFFECT_RENDER_FUNCS_H

struct Particle;

extern "C" {
void EffectRender_Begin2D(void);
void EffectRender_Begin3D(void);
void EffectRender_BeginStub(void);
int EffectRender_ClearTexture(int a, int b, int c, int d);
void EffectRender_End(void);
void *EffectRender_GetContext(void);
void EffectRender_ResetColor(void);
int EffectRender_ResetDepth(void);
void EffectRender_ResetState(void);
void EffectRender_ResetTexCount(void);
void EffectRender_SetDepthTest(Particle *particle, unsigned int arg1);
void EffectRender_SetProjection(int mode);
}

#endif
