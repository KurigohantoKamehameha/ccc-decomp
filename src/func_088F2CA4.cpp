#include "game/vec.h"

struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec3W eye; Vec3W at; Vec3W up; };
extern "C" void func_088F2CA4(Camera* c, const Vec3W* v){ c->up = *v; c->dirty |= 2; }
