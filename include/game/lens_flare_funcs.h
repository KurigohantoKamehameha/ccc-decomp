#ifndef GAME_LENS_FLARE_FUNCS_H
#define GAME_LENS_FLARE_FUNCS_H

typedef struct LensFlareQuad LensFlareQuad;
typedef struct Obj4EF Obj4EF;
typedef struct Trail Trail;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void LensFlare_Build(void *o);
int LensFlare_BuildKeys(Vec3 *out, int n, Trail *trail, Vec3 *from, Vec3 *to);
void LensFlare_BuildQuads(LensFlareQuad *a0, unsigned int *a1, int a2, Vec3 *a3, Obj4EF *t0);
void LensFlare_GetEndPoint(Vec3 *out, const Vec3 *p);
#ifdef __cplusplus
}
#endif

#endif
