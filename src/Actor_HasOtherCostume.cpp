#include "game/actor.h"

extern "C" int Actor_GetMaleCostumePart1(Actor *);
extern "C" int Actor_GetFemaleCostumePart1(Actor *);
extern "C" int Actor_HasOtherCostume(Actor *actor)
{
    if (!actor)
        return 0;
    if (actor->id == 1) {
        switch (Actor_GetFemaleCostumePart1(actor)) {
        case 2:
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            int one = 1;
            return one;
        default:
            one = 1;
            return one;
        }
    } else if (actor->id == 0) {
        switch (Actor_GetMaleCostumePart1(actor)) {
        case 0:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
            int unit = 1;
            return unit;
        }
    }
    return 0;
}
