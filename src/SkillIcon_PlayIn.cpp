#include "game/layout_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/layout_globals.h"

extern "C" {

void SkillIcon_PlayIn(void *arg0)
{
    int temp_a1;
    signed char *new_var2;
    int new_var;
    void *temp_s0;
    temp_a1 = *((int *)(((signed char *)arg0) - -0x58));
    new_var = temp_a1;
    if (new_var != 9) {
        new_var2 = (signed char *)arg0;
        ;
        if (new_var != 0xB) {
            Layout_ClearFlags((Layout *)(void *)(new_var2 + 0x50), g_LayoutHidden);
            Layout_PlayMotion((Layout *)(void *)(new_var2 + 0x50), 9, 1, 0);
        }
    }
}
}
