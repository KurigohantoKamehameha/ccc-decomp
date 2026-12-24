#include "game/screen_state.h"
struct O;
extern "C" void EventUI_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void EventUI_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    EventUI_SetStateRef((O *)s, &x, b);
}
