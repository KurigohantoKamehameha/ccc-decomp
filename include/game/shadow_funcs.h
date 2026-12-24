#ifndef GAME_SHADOW_FUNCS_H
#define GAME_SHADOW_FUNCS_H

struct Camera;
struct CollisionMesh;
struct Model;
struct Shadow;
struct Vec4;

extern "C" {
void Shadow_BeginDraw(void *arg);
void Shadow_BeginPass(void);
void *Shadow_BuildCopyList(int arg0);
void *Shadow_Create(Model *owner);
void Shadow_Delete(Shadow *o);
void Shadow_DrawOnGround(Shadow *o, CollisionMesh *collisionMesh, int *seen, int unused, void *a, float alpha);
void Shadow_DrawTriangle(Vec4 *p, int a, unsigned int color);
void Shadow_EndDraw(void *arg);
void Shadow_EndPass(void);
void Shadow_RenderModelStub(Camera *camera);
unsigned int *Shadow_WriteAddress(unsigned int *p, int a, int b, int c, unsigned int d);
}

#endif
