#include "game/screen_state.h"
#include "game/skill_icon_funcs.h"

extern "C" void SkillIcon_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SkillIcon_SetStateRef(state, &copy, force);
}
