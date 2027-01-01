#include "game/addr.h"
#include "game/render_task.h"
#include "game/mob_part.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/vec.h"

int LayoutMob_GetPartImage(Mob *mob, Addr part, int *image)
{
    int found;
    if (!mob)
        return 0;
    if (!mob->layout)
        return 0;
    found = Mob_GetPartImage(mob->layout, part, 0);
    if (found < 0)
        return 0;
    *image = found;
    return 1;
}

void LayoutMob_Draw(Mob *mob, float x, float y)
{
    if (mob && mob->layout)
        Mob_Draw(mob->layout, x, y, 0);
}

int LayoutMob_GetPartCount(Mob *mob)
{
    if (!mob)
        return 0;
    return Mob_GetPartCount(mob->layout);
}

Addr LayoutMob_FindPart(Mob *mob, const char *name)
{
    if (!mob)
        return -1;
    return Mob_FindPart(mob->layout, name);
}

MobPart *LayoutMob_GetPart(Mob *mob, Addr part)
{
    int count = LayoutMob_GetPartCount(mob);
    if (count <= 0)
        return 0;
    if (!(part < count))
        return 0;
    if (!mob->layout)
        return 0;
    return (MobPart *)mob->layout->tasks + part;
}

MobPart *LayoutMob_GetPartNamed(Mob *mob, const char *name)
{
    int part;
    part = LayoutMob_GetPartCount(mob);
    if (part <= 0 || !mob->layout || (part = Mob_FindPart(mob->layout, name), part < 0)) {
        return 0;
    }
    return (MobPart *)mob->layout->tasks + part;
}

void LayoutMob_SetPartNamed(Mob *mob, const char *name, const MobPart *task)
{
    if (task) {
        MobPart *part = LayoutMob_GetPartNamed(mob, name);
        if (part)
            *part = *task;
    }
}

LayoutColor LayoutMob_GetPartColorNamed(Mob *mob, const char *name)
{
    LayoutColor color;
    Addr part;
    color.word = 0;
    part = LayoutMob_FindPart(mob, name);
    if (part < 0)
        return color;
    if (mob)
        color = Mob_GetPartColor(mob->layout, part);
    return color;
}

void LayoutMob_SetPartColorNamed(Mob *mob, const char *name, LayoutColor color)
{
    Addr part = LayoutMob_FindPart(mob, name);
    if (part >= 0 && mob)
        Mob_SetPartColor(mob->layout, part, color);
}

int LayoutMob_GetPartPosNamed(Mob *mob, Addr name, Vec4 *out)
{
    struct Vec4 pos;
    Addr part = LayoutMob_FindPart(mob, (const char *)name);
    if (part < 0)
        return 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Mob_GetPartPos(mob->layout, part, &pos);
    out->x = pos.x;
    out->y = pos.y;
    return 1;
}

bool LayoutMob_ShowPartNamed(Mob *mob, Addr name, bool shows)
{
    return LayoutMob_ShowPart(mob, (void *)LayoutMob_FindPart(mob, (const char *)name), shows);
}

bool LayoutMob_ShowPart(Mob *mob, void *part, bool shows)
{
    struct MobPart *mobPart = LayoutMob_GetPart(mob, (Addr)part);
    if (!mobPart)
        return false;
    if (shows == true)
        mobPart->flags &= ~RENDER_TASK_NO_IMAGE;
    else
        mobPart->flags |= RENDER_TASK_NO_IMAGE;
    return true;
}

void LayoutMob_SetLayer(Mob *mob, int layer)
{
    if (mob == 0) {
        return;
    }
    LayoutScript_SetLayer((void *)AS_POINTER(*(int *)&mob->layout), layer, (*(int *)&mob->layout));
}
