#include "game/screen_state.h"
struct O;
extern "C" void DungeonSelect_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void DungeonSelect_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    DungeonSelect_SetStateRef(s, &x, b);
}
