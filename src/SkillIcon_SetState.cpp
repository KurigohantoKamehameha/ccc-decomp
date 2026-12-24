#include "game/screen_state.h"
struct O;
extern "C" void SkillIcon_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void SkillIcon_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SkillIcon_SetStateRef(s, &x, b);
}
