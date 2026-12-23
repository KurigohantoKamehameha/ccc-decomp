#include "game/actor.h"

extern float func_088F88E0(void *, int, int);
extern void func_088F83BC(void *, void *, int, int, int, unsigned int, float);
void func_0882213C(Actor *a, Actor *b, int arg, int mode, float value)
{
    if (mode == 13 || 14 == mode) {
        mode = a->turnSpeed > 0.0f ? 14 : 13;
        if (0.0f == func_088F88E0(a->model, -1, mode))
            mode = 3;
    }
    func_088F83BC(a->model, b->model, arg, mode, b->id, b->settings->flags & 0x40, value);
}
