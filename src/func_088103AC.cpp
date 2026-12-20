#include "game/funcs.h"
#include "game/protos.h"
struct Matrix { float m[4][4]; };
struct State { Matrix a, b, c, d, e, f; int id; unsigned char active; };
extern "C" State *func_088103AC(State *state)
{
    state->id = -1;

    Matrix *b = &state->b;
    Matrix *c = &state->c;
    Matrix *d = &state->d;
    Matrix *e = &state->e;
    Matrix *f = &state->f;
    state->active = 0;
    Vfpu_Mat4Identity(&state->a);
    Vfpu_Mat4Identity(b);
    Vfpu_Mat4Identity(c);
    Vfpu_Mat4Identity(d);
    Vfpu_Mat4Identity(e);
    Vfpu_Mat4Identity(f);
    return state;
}
