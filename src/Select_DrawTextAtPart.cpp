#include "game/mob_part.h"
#include "game/mob_layout.h"
#include "game/mob.h"
#include "game/select_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

int Text_Draw(float, float, float, float, int, int, const char *, int, int, int, int, int, int, int, int);

void Select_DrawTextAtPart(Select *select, Mob *o, int x, int y, const char *name, const char *text, int rgb)
{
    int i = Mob_FindPart((Script *)((MobLayout *)o->layout), name);
    if (i == -1)
        return;
    {
        MobPart *p = &((MobPart *)((MobLayout *)o->layout)->parts)[i];
        float px = p->mtx[12];
        float py = p->mtx[13];
        int c = (p->color.rgba[3] << 24) | (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF);
        Text_Draw(p->mtx[12] + x, p->mtx[13] + 8.0f + y + 1.0f, 1.0f, 1.0f, 0xF, -1, text, 0, c, 0, 0x200000, 0,
            p->priority, 0, 0);
    }
}
#ifdef __cplusplus
}
#endif
