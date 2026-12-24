#ifndef GAME_LENS_FLARE_FUNCS_H
#define GAME_LENS_FLARE_FUNCS_H

struct Obj4EF;
struct Quad;
struct Trail;
struct Vec3;

extern "C" {
void LensFlare_Build(void *o);
int LensFlare_BuildKeys(Vec3 *out, int n, Trail *trail, Vec3 *from, Vec3 *to);
void LensFlare_BuildQuads(Quad *a0, unsigned int *a1, int a2, Vec3 *a3, Obj4EF *t0);
void LensFlare_GetEndPoint(Vec3 *out, const Vec3 *p);
}

#endif
