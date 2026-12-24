#include "game/actor.h"
#include "game/chara_funcs.h"

void Chara_SetParamLevel(Actor *actor, int charaId)
{
    if (actor->kind == 0) {
        return;
    }
    if (actor->kind == 1) {
        return;
    }
    actor->charaId = charaId;
    Chara_InitParams(actor, 1, (void *)(*(int *)&actor->data), 1);
    Chara_RecalcMaxMp(actor, 0);
    Chara_FillMp(actor, 1, 0);
}
