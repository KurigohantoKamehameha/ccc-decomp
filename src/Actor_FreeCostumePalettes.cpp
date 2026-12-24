#include "game/actor_funcs.h"
#include "game/costume_palettes_funcs.h"

extern "C" {
void Actor_FreeCostumePalettes(Actor *actor, int mode)
{
    switch (mode) {
    case 0:
    case 1:
        if (actor->costumePack) {
            CostumePalettes_Dtor((int)actor->costumePack, 3);
            actor->costumePack = 0;
        }
        break;
    }
}
}
