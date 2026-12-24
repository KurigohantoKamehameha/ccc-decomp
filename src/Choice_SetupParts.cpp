#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/choice.h"
#include "game/layout.h"
#include "game/mob_part.h"
#include "game/mob.h"
extern "C" {

extern const char *D_08A29554[1];
extern char D_089BCD20[1];
extern int Mob_FindPart(MobLayout *, const char *);
extern void Mob_SetPartOffset(MobLayout *, int, Vec3A *);
extern void Choice_PositionCursor(Choice *);
extern void Task_SetEnabled(Choice *, int);
extern void MenuIndicator_Init(void *);
extern void Layout_SetPriority(void *, int);
extern void Layout_SetLayer(void *, int);

void Choice_SetupParts(Choice *s0, int s1, int arg2)
{
    for (int zi = 0; zi < s0->rowCount; zi++) {
        int idx = Mob_FindPart(((MobLayout *)((Mob *)s0->mob)->layout), D_08A29554[zi]);
        if (idx >= 0) {
            ((MobPart *)((MobLayout *)((Mob *)s0->mob)->layout)->parts)[idx].flags =
                ((MobPart *)((MobLayout *)((Mob *)s0->mob)->layout)->parts)[idx].flags & ~4;
        }
    }
    for (int zi = s0->rowCount; zi < 6; zi++) {
        int idx = Mob_FindPart(((MobLayout *)((Mob *)s0->mob)->layout), D_08A29554[zi]);
        if (idx >= 0) {
            ((MobPart *)((MobLayout *)((Mob *)s0->mob)->layout)->parts)[idx].flags |= 4;
        }
    }
    int root = Mob_FindPart(((MobLayout *)((Mob *)s0->mob)->layout), D_089BCD20);
    for (int zi = 0; zi < ((MobLayout *)((Mob *)s0->mob)->layout)->count; zi++) {
        if (root == zi) {
            continue;
        }
        Vec3A v;
        v.x = 0.0f;
        Vec3A *pk_v = &v;
        v.y = (float)(s0->rowCount * -21 / 2);
        v.z = 0.0f;
        Mob_SetPartOffset(((MobLayout *)((Mob *)s0->mob)->layout), zi, &v);
    }
    s0->row = s1;
    Choice_PositionCursor(s0);
    s0->step = 0;
    s0->flags &= ~1;
    Task_SetEnabled(s0, 1);
    MenuIndicator_Init(s0->surface);
    Layout_SetPriority(s0->surface, 0xC);
    Layout_SetLayer(s0->surface, 0);
}
}
