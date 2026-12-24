#include "game/screen_state.h"
#include "game/skill_icon_funcs.h"
struct O;

extern "C" void SkillIcon_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SkillIcon_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
