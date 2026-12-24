#include "game/actor.h"

extern "C" int Chara_InitParams(Actor *, int, int, int);
extern "C" int Chara_RecalcMaxMp(Actor *, int);
extern "C" int Chara_FillMp(Actor *, int, int);

extern "C" void Chara_SetParamLevel(Actor *actor, int charaId)
{
    if (actor->kind == 0) {
        return;
    }
    if (actor->kind == 1) {
        return;
    }
    actor->charaId = charaId;
    Chara_InitParams(actor, 1, (*(int *)&actor->data), 1);
    Chara_RecalcMaxMp(actor, 0);
    Chara_FillMp(actor, 1, 0);
}
