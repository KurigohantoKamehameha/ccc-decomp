#ifndef GAME_PLANE_FUNCS_H
#define GAME_PLANE_FUNCS_H

struct Plane;
struct Vec3Copy;

extern "C" {
Plane *Plane_FromPoints(Plane *pl, const Vec3Copy *a, const Vec3Copy *b, const Vec3Copy *c);
}

#endif
