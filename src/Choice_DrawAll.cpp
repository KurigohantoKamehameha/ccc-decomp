#include "game/choice.h"
#include "game/mob.h"

extern "C" {
void Mob_Draw(int, float, float, void *);
void Choice_Draw(struct Choice *, int);
void MenuIndicator_Draw(void *);

void Choice_DrawAll(Choice *o, int arg1, int arg2, int arg3)
{
    int i;
    Mob_Draw((int)(((struct Mob *)o->mob)->layout), 0.0f, 0.0f, 0);
    for (i = 0; i < o->rowCount; i++)
        Choice_Draw(o, i);
    MenuIndicator_Draw(o->surface);
}
}
