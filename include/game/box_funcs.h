#ifndef GAME_BOX_FUNCS_H
#define GAME_BOX_FUNCS_H

typedef struct Mat44A Mat44A;
typedef struct Mat4A Mat4A;
typedef struct Vec3 Vec3;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
int Box_ContainsPoint(Vec3 *point, Vec3 *low, Vec3 *high, const Mat44A *a3);
float Box_GetDistance(Vec4 *pos, Vec4 *low, Vec4 *high, Mat4A *box);
#ifdef __cplusplus
}
#endif

#endif
