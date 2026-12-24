#include "game/actor.h"
#include "game/chara_id_funcs.h"

extern "C" void Chara_GetKind(Actor *actor)
{
    CharaId_Kind((int)(actor->charaId));
}
