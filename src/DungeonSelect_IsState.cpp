#include "game/screen_state.h"
struct O;
extern "C" bool DungeonSelect_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool DungeonSelect_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return DungeonSelect_StateRefEquals(s, &x);
}
