#include "game/actor.h"

extern "C" int Chara_GetKind(Actor *);
extern "C" int Chara_GetMaxHp(Actor *);
extern "C" void Chara_SetHp(Actor *, int);

extern "C" void Chara_FillHp(Actor *actor, unsigned char f, int arg2)
{
    if (actor->charaId != -1 && actor->data && !f)
        Chara_SetHp(actor, Chara_GetMaxHp(actor));
}
