#ifndef GAME_FRUSTUM_FUNCS_H
#define GAME_FRUSTUM_FUNCS_H

typedef struct Plane Plane;
typedef struct Vec3 Vec3;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
Vec3WA *Frustum_GetFace(Vec3WA *d, Vec3WA *s, int k);
int Frustum_TestSphere(Vec3 *a0, Plane *a1, void *a2, int a3, float f0);
#ifdef __cplusplus
}
#endif

#endif
