#include "game/hunting_get.h"
#include "game/mob.h"
#include "game/hunting_get_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

void HuntingGet_Draw(HuntingGet *huntingGet)
{
    if (huntingGet->phase == 10)
        Mob_Draw(((struct Mob *)huntingGet->mob)->layout, 0.0f, 0.0f, 0);
}
