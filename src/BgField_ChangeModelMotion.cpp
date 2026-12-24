#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/motion_funcs.h"
#include "game/libc_funcs.h"
#include "game/bg_field_globals.h"

extern "C" {
void Model_AddMotion(void *, void *);
void Model_PlayMotion(float, void *, int, int, int, int);

void BgField_ChangeModelMotion(BgField *bgField, int i, int n)
{
    char buf[256];
    struct BgFieldModel *e = &((struct BgFieldModel *)bgField->models)[i];
    if (e && (e->flags & 1)) {
        memset(buf, 0, 0xFF);
        sprintf(buf, D_08A1FFE4, bgField->id, n);
        Motion_Release((Motion *)&e->motion);
        Motion_LoadFileMode4((Motion *)&e->motion, buf);
        e->motionId = 0;
        Model_AddMotion(((char *)&e->model), ((char *)&e->motion));
        Model_PlayMotion(0.0f, ((char *)&e->model), 0, 0, 1, 0);
    }
}
}
