#include "game/screen_state.h"
struct Phase;
struct O;
extern "C" void Task_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Task_SetState(Phase *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Task_SetStateRef((O *)s, &x, b);
}
