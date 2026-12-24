#include "game/actor_funcs.h"

extern "C" {
void CostumePalettes_Dtor(void *, int);

void Actor_FreeCostumePalettes(Actor *actor, int mode)
{
    switch (mode) {
    case 0:
    case 1:
        if (actor->costumePack) {
            CostumePalettes_Dtor(actor->costumePack, 3);
            actor->costumePack = 0;
        }
        break;
    }
}
}
