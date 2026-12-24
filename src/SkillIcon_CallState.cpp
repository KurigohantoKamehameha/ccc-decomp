#include "game/skill_icon_funcs.h"

struct O;
typedef void (O::*Fn)();

void SkillIcon_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
