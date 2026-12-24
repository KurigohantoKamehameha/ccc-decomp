#ifndef GAME_FRUSTUM_FUNCS_H
#define GAME_FRUSTUM_FUNCS_H

struct Plane;
struct Vec3;
struct Vec3WA;

extern "C" {
Vec3WA *Frustum_GetFace(Vec3WA *d, Vec3WA *s, int k);
int Frustum_TestSphere(Vec3 *a0, Plane *a1, void *a2, int a3, float f0);
}

#endif
