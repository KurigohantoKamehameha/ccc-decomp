#ifndef GAME_BOX_FUNCS_H
#define GAME_BOX_FUNCS_H

struct Mat44A;
struct Mat4A;
struct Vec3;
struct Vec4;

extern "C" {
int Box_ContainsPoint(Vec3 *a0, Vec3 *a1, Vec3 *a2, const Mat44A *a3);
float Box_GetDistance(Vec4 *pos, Vec4 *mn, Vec4 *mx, Mat4A *obj);
}

#endif
