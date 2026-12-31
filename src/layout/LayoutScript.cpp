#include "game/addr.h"
#include "game/render_task.h"
#include "game/layout_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/mob_funcs.h"
#include "game/mob_part.h"
#include "game/sg_funcs.h"

int LayoutScript_GetPartCount(Script *script)
{
    return Mob_GetPartCount(script);
}

Addr LayoutScript_FindPart(Script *script, const char *name)
{
    return Mob_FindPart(script, name);
}

MobPart *LayoutScript_GetPart(Script *script, Addr part)
{
    int count = LayoutScript_GetPartCount(script);
    if (count <= 0)
        return 0;
    if (!(part < count))
        return 0;
    if (!script)
        return 0;
    return (MobPart *)script->tasks + part;
}

bool LayoutScript_ShowPart(void *script, void *part, bool on)
{
    struct MobPart *mobPart = (MobPart *)LayoutScript_GetPart((Script *)script, (Addr)part);
    if (!mobPart)
        return false;
    if (on == true)
        mobPart->flags &= ~RENDER_TASK_NO_IMAGE;
    else
        mobPart->flags |= RENDER_TASK_NO_IMAGE;
    return true;
}

struct S1 {
    char pad0[0xD0];
    int layer;
};

void LayoutScript_SetLayer(void *scriptArg, int layer, int unused)
{
    S1 *script = (S1 *)scriptArg;
    if (script != 0) {
        script->layer = layer;
        return;
    }
}

int LayoutScript_GetPartPriorityNamed(Layout *script, Addr name)
{
    return LayoutScript_GetPartPriority((Addr)script, LayoutScript_FindPart((Script *)script, (const char *)name));
}

int LayoutScript_GetPartPriority(Addr script, Addr part)
{
    if (!(part >= 0)) {
        return -1;
    }
    int result = Mob_GetPartPriority((Script *)script, part);
    return result;
}

void LayoutScript_SetPartPriorityNamed(Layout *script, Addr name, int priority)
{
    LayoutScript_SetPartPriority((Addr)script, LayoutScript_FindPart((Script *)script, (const char *)name), priority);
}

void LayoutScript_SetPartPriority(Addr script, Addr part, int priority)
{
    if (part < 0) {
        return;
    }
    Mob_SetPartPriority((Script *)script, part, priority);
}

extern void LayoutScript_ShowPartNamed(Layout *script, Addr id, bool on)
{
    LayoutScript_ShowPart(script, (void *)LayoutScript_FindPart((Script *)script, (const char *)id), on);
}
