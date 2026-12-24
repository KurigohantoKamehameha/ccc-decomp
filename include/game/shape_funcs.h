#ifndef GAME_SHAPE_FUNCS_H
#define GAME_SHAPE_FUNCS_H

typedef struct Shape Shape;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
int Shape_ContainsPoint(const Vec4A *origin, const Shape *shape, const Vec4A *point);
#ifdef __cplusplus
}
#endif

#endif
