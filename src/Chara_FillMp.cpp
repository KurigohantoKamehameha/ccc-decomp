#include "game/actor.h"
#include "game/chara_funcs.h"

void Chara_FillMp(Actor *actor, unsigned char f, int arg2)
{
    if (actor->charaId != -1 && actor->data && !f)
        Chara_SetMp(actor, Chara_GetMaxMp(actor));
}
