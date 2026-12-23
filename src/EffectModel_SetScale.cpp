#include "game/effect_model.h"

struct T { char pad[0x10]; float x, y, z; };

extern "C" void EffectModel_SetScale(struct EffectModel *s, float x, float y, float z){ struct T *t = ((struct T *)s->model); t->x = x; t->y = y; t->z = z; }
