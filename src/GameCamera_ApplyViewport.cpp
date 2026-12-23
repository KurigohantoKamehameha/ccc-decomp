#include "game/funcs.h"
struct S { char pad[0x50]; char v[4]; };
extern "C" void GameCamera_ApplyViewport(S* s){ Camera_ApplyViewport(s->v); }
