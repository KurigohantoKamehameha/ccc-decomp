#include "game/bg_field.h"
#include "game/bg_field_model.h"
extern "C" {



float Motion_GetLength(void *);
void BgField_SetModelFrame(BgField *m, int idx, int val) {
    BgFieldModel *e = &((BgFieldModel *)m->models)[idx];
    if (e != 0 && (e->flags & 1)) {
        float f = (float)val;
        if (f >= Motion_GetLength(e->model.motion)) {
            f = Motion_GetLength(e->model.motion);
        }
        e->model.frame = f;
    }
}

}
