#include "game/actor.h"
#include "game/funcs.h"

extern "C" void Chara_GetKind(Actor* s){ CharaId_Kind((int)(s->charaId)); }
