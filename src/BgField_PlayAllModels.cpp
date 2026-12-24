#include "game/bg_field.h"
#include "game/bg_field_model.h"
#ifdef __cplusplus
extern "C" {
#else
typedef unsigned char bool;
#endif

float Motion_GetLength(void *);
void Model_Update(void *);

static inline void SetLoop(BgFieldModel *e, unsigned char v)
{
    e->model.motionPaused = v;
}

static inline void SetPos(BgFieldModel *e, float v)
{
    e->model.speedScale = v;
}

void BgField_PlayAllModels(BgField *bgField, bool back)
{
    int i;
    BgFieldModel *e = 0;
    for (i = 0; i < 5; i++) {
        e = &((BgFieldModel *)bgField->models)[i];
        if (!e)
            continue;
        if (!(e->flags & 1))
            continue;
        if (e->model.motion) {
            e->model.frame = Motion_GetLength(e->model.motion) <= 0.0f ? Motion_GetLength(e->model.motion) : 0.0f;
            if (back)
                SetPos(e, 0.0f);
            else
                SetPos(e, 1.0f);
            Model_Update(((char *)&e->model));
        }
        SetLoop(e, back);
    }
}
#ifdef __cplusplus
}
#endif
