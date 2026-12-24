#include "game/screen_state.h"
struct O;
extern "C" void MainMenu_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void MainMenu_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    MainMenu_SetStateRef(s, &x, b);
}
