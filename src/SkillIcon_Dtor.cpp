#include "game/funcs.h"
#include "game/skill_icon.h"
extern "C" char SkillIcon_vtable[1];
extern "C" void SkillIconState_Dtor(void *, int);

extern "C" void SkillIcon_Dtor(struct SkillIcon *icon, int f)
{
    if (icon) {
        icon->vtable = (void *)SkillIcon_vtable;
        Layout_Release(((char *)&icon->layout));
        LayoutRes_Unload(0x22);
        SkillIconState_Dtor(((char *)&icon->state), 2);
        Layout_Delete((int)(((char *)&icon->layout)), 2);
        Task_Dtor(icon, 0);
        if (f & 1)
            Mem_Free(icon);
    }
}
