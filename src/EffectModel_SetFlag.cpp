#include "game/model.h"
#include "game/effect_model.h"

static inline void sa(struct EffectModel *s, unsigned char v)
{
    ((struct Model *)s->model)->motionPaused = v;
}

static inline void sb(struct EffectModel *s, unsigned char v)
{
    ((struct Model *)s->model)->uvPaused = v;
}

static inline void sc(struct EffectModel *s, unsigned char v)
{
    ((struct Model *)s->model)->colorPaused = v;
}

static inline void sd(struct EffectModel *s, unsigned char v)
{
    ((struct Model *)s->model)->materialPaused = v;
}

extern "C" void EffectModel_SetFlag(EffectModel *effectModel, unsigned char v)
{
    sa(effectModel, v);
    sb(effectModel, v);
    sc(effectModel, v);
    sd(effectModel, v);
}
