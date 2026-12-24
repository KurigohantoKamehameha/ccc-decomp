#include "game/actor_funcs.h"

extern void Action_GetTargets(int *, int *, int *);
extern void Action_Apply(Actor *, Actor *, Actor *, int *);
void Actor_ApplyFieldEffect(Actor *arg)
{
    Actor *a = Actor_FindByKind(0);
    Actor *b = Actor_FindByKind(1);
    Actor *target[2];
    int x, y, i;
    target[0] = target[1] = 0;
    Action_GetTargets(&arg->f4, &x, &y);
    switch (y) {
    case 0:
        target[0] = a;
        break;
    case 1:
        target[0] = b;
        break;
    case 2:
        target[0] = a;
        target[1] = b;
        break;
    }
    for (i = 0; i < 2; i++) {
        if (target[i]) {
            int out = -1;
            Action_Apply(a, target[i], arg, &out);
            target[i]->fieldEffectId = arg->id;
            target[i]->fieldEffectGroup = arg->group;
        }
    }
}
