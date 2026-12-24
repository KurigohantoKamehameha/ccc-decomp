#include "game/actor.h"
#include "game/funcs.h"

extern "C" void Chara_GetKind(Actor *actor)
{
    CharaId_Kind((int)(actor->charaId));
}
