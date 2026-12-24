#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/bg_field_funcs.h"

extern "C" {
void BgField_StartModelFade(BgField *group, int index, int duration, float start, float end)
{
    BgFieldModel *entry = &((BgFieldModel *)group->models)[index];
    if (entry) {
        entry->fadeActive = 1;
        entry->fadeFrom = start;
        entry->fadeTo = end;
        entry->fadeTime = 0;
        entry->fadeDuration = duration;
        entry->model.alpha = (int)(start * 255.0f);
        entry->model.flags |= 0x40;
    }
}
}
