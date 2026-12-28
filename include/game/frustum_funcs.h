#ifndef GAME_FRUSTUM_FUNCS_H
#define GAME_FRUSTUM_FUNCS_H

typedef struct Plane Plane;
typedef struct Vec3 Vec3;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
Vec3WA *Frustum_GetFace(Vec3WA *out, Vec3WA *corners, int face);
int Frustum_TestSphere(Vec3 *center, Plane *planes, void *corners, int positive, float radius);
#ifdef __cplusplus
}
#endif

#endif
