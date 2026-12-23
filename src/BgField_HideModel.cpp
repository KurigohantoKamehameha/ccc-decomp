#include "game/bg_field.h"

struct E { unsigned flags; char pad[0x6C0 - 4]; };

extern "C" void BgField_HideModel(BgField *s, int i){ E *e = &((E *)s->models)[i]; if (e && (e->flags & 1)) { e->flags &= ~1; e->flags |= 0x20; } }
