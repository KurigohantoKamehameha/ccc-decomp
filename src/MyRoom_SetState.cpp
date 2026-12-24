#include "game/screen_state.h"
struct O;
extern "C" void MyRoom_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void MyRoom_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    MyRoom_SetStateRef(s, &x, b);
}
