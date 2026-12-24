#include "game/skill_icon.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/skill_icon_state_funcs.h"
#include "game/task_funcs.h"
#include "game/skill_icon_globals.h"

void SkillIcon_Dtor(SkillIcon *icon, int f)
{
    if (icon) {
        icon->vtable = (void *)SkillIcon_vtable;
        Layout_Release(&icon->layout);
        LayoutRes_Unload(0x22);
        SkillIconState_Dtor(((char *)&icon->state), 2);
        Layout_Delete((Layout *)(int)(((char *)&icon->layout)), 2);
        Task_Dtor((Task *)icon, 0);
        if (f & 1)
            Mem_Free(icon);
    }
}
