#ifndef GAME_SPHERE_FUNCS_H
#define GAME_SPHERE_FUNCS_H

struct Vec3Copy;

extern "C" {
int Sphere_GetOverlap(const Vec3Copy *a, const Vec3Copy *b, float *out, float r0, float r1);
int Sphere_Overlaps(const Vec3Copy *a, const Vec3Copy *b, float r0, float r1);
}

#endif
