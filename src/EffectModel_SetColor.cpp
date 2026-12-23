#include "game/effect_model.h"

struct FU { unsigned f; char pad[0x1DC]; int v; };

extern "C" void EffectModel_SetColor(struct EffectModel *t, int v){ if (t) { struct FU *u = ((struct FU *)t->model); u->v = v; u->f |= 0x80; } }
