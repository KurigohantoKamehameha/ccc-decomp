#ifndef GAME_PLANE_FUNCS_H
#define GAME_PLANE_FUNCS_H

typedef struct Plane Plane;
typedef struct Vec3Copy Vec3Copy;

#ifdef __cplusplus
extern "C" {
#endif
Plane *Plane_FromPoints(Plane *pl, const Vec3Copy *a, const Vec3Copy *b, const Vec3Copy *c);
#ifdef __cplusplus
}
#endif

#endif
