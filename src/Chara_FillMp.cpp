#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);
extern "C" int Chara_GetMaxMp(Actor *);
extern "C" void Chara_SetMp(Actor *, int);

extern "C" void Chara_FillMp(Actor *actor, unsigned char f, int arg2)
{
    if (actor->charaId != -1 && actor->data && !f)
        Chara_SetMp(actor, Chara_GetMaxMp(actor));
}
