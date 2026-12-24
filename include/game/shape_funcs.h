#ifndef GAME_SHAPE_FUNCS_H
#define GAME_SHAPE_FUNCS_H

struct Shape;
struct Vec4A;

extern "C" {
int Shape_ContainsPoint(const Vec4A *origin, const Shape *shape, const Vec4A *point);
}

#endif
