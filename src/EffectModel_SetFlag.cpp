#include "game/effect_model.h"

struct PP { char pad[0x1C0]; unsigned char a, b, c, d; };

static inline void sa(struct EffectModel *s, unsigned char v){ ((struct PP *)s->model)->a = v; }
static inline void sb(struct EffectModel *s, unsigned char v){ ((struct PP *)s->model)->b = v; }
static inline void sc(struct EffectModel *s, unsigned char v){ ((struct PP *)s->model)->c = v; }
static inline void sd(struct EffectModel *s, unsigned char v){ ((struct PP *)s->model)->d = v; }
extern "C" void EffectModel_SetFlag(struct EffectModel *s, unsigned char v){ sa(s, v); sb(s, v); sc(s, v); sd(s, v); }
