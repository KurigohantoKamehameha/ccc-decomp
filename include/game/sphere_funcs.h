#ifndef GAME_SPHERE_FUNCS_H
#define GAME_SPHERE_FUNCS_H

typedef struct Vec3Copy Vec3Copy;

#ifdef __cplusplus
extern "C" {
#endif
int Sphere_GetOverlap(const Vec3Copy *a, const Vec3Copy *b, float radius0, float radius1, float *out);
int Sphere_Overlaps(const Vec3Copy *a, const Vec3Copy *b, float radius0, float radius1);
#ifdef __cplusplus
}
#endif

#endif
