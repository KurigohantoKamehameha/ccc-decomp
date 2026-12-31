#ifndef GAME_SHADOW_FUNCS_H
#define GAME_SHADOW_FUNCS_H

#include "game/addr.h"

typedef struct Camera Camera;
typedef struct CollisionMesh CollisionMesh;
typedef struct Model Model;
typedef struct Shadow Shadow;
typedef struct ShadowView ShadowView;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
void Shadow_BeginDraw(void *arg);
void Shadow_BeginPass(void);
void *Shadow_BuildCopyList(Addr arg0);
void *Shadow_Create(Model *owner);
void Shadow_Delete(Shadow *shadow);
void Shadow_DrawOnGround(Shadow *shadow, CollisionMesh *collisionMesh, int *seen, Addr unused, void *actor, float alpha);
void Shadow_DrawTriangle(Vec4 *points, int a, unsigned int color);
void Shadow_EndDraw(void *arg);
void Shadow_EndPass(void);
void Shadow_RenderModel(Shadow *shadow, ShadowView *actor, unsigned int color);
void Shadow_RenderModelStub(Camera *camera);
unsigned int *Shadow_WriteAddress(unsigned int *cursor, int highCmd, int lowCmd, unsigned int param, UAddr address);
#ifdef __cplusplus
}
#endif

#endif
