#include "game/effect_model.h"

struct T { unsigned f; char pad[0x140]; unsigned char a; };

extern "C" void EffectModel_SetAlpha(struct EffectModel *s, float v){ if (s) { struct T *t = ((struct T *)s->model); t->f |= 0x40; t->a = (int)(v * 255.0f); } }
