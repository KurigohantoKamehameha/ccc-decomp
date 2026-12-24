#ifndef GAME_MODEL_CLIP_FUNCS_H
#define GAME_MODEL_CLIP_FUNCS_H

struct Model;
struct Plane;
struct TexColorVertex;
struct Vec4;

extern "C" {
int ModelClip_ClipTriangle(int fmt, Plane *plane, int n, TexColorVertex *src);
int ModelClip_Draw(Model *model);
int ModelClip_DrawStrip(void *ctx, void *a, int b, int c, TexColorVertex *texColorVertex, unsigned int n);
float ModelClip_GetPlaneDistance(const Vec4 *p, const Vec4 *n);
void ModelClip_TransformPlane(Vec4 *out, Vec4 *plane, Vec4 *m);
int ModelClip_UpdatePlanes(void);
}

#endif
