#include "game/render_task.h"
#include "game/mob_part.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/vec.h"

int LayoutMob_GetPartImage(Mob *mob, int part, int *image)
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

int LayoutMob_FindPart(Mob *mob, const char *name)
{
    if (!mob)
        return -1;
    return Mob_FindPart(mob->layout, name);
}

MobPart *LayoutMob_GetPart(Mob *mob, int part)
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
    int part;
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
    int part = LayoutMob_FindPart(mob, name);
    if (part >= 0 && mob)
        Mob_SetPartColor(mob->layout, part, color);
}

int LayoutMob_GetPartPosNamed(Mob *mob, int name, Vec4 *out)
{
    struct Vec4 v;
    int i = LayoutMob_FindPart(mob, (const char *)name);
    if (i < 0)
        return 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Mob_GetPartPos(mob->layout, i, &v);
    out->x = v.x;
    out->y = v.y;
    return 1;
}

bool LayoutMob_ShowPartNamed(Mob *mob, int id, bool on)
{
    return LayoutMob_ShowPart(mob, (void *)LayoutMob_FindPart(mob, (const char *)id), on);
}

bool LayoutMob_ShowPart(Mob *mob, void *part, bool on)
{
    struct MobPart *mobPart = (MobPart *)LayoutMob_GetPart(mob, (int)part);
    if (!mobPart)
        return false;
    if (on == true)
        mobPart->flags &= ~RENDER_TASK_NO_IMAGE;
    else
        mobPart->flags |= RENDER_TASK_NO_IMAGE;
    return true;
}

void LayoutMob_SetLayer(Mob *mob, int p1)
{
    if (mob == 0) {
        return;
    }
    LayoutScript_SetLayer((void *)(*(int *)&mob->layout), p1, (*(int *)&mob->layout));
}
