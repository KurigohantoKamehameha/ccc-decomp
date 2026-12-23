#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct State { Mat44 a, b, c, d, e, f; int id; unsigned char active; };
extern "C" State *LookPose_Ctor(State *state)
{
    state->id = -1;

    Mat44 *b = &state->b;
    Mat44 *c = &state->c;
    Mat44 *d = &state->d;
    Mat44 *e = &state->e;
    Mat44 *f = &state->f;
    state->active = 0;
    Vfpu_Mat4Identity(&state->a);
    Vfpu_Mat4Identity(b);
    Vfpu_Mat4Identity(c);
    Vfpu_Mat4Identity(d);
    Vfpu_Mat4Identity(e);
    Vfpu_Mat4Identity(f);
    return state;
}
