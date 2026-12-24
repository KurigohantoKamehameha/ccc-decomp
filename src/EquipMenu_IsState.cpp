#include "game/screen_state.h"
struct O;
extern "C" bool EquipMenu_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool EquipMenu_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return EquipMenu_StateRefEquals(s, &x);
}
