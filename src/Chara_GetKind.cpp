#include "game/funcs.h"
struct S { char pad[0x1B90]; void* v; };
extern "C" void Chara_GetKind(S* s){ CharaId_Kind((int)(s->v)); }
