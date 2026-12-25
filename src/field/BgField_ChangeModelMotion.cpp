#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/libc_funcs.h"
#include "game/bg_field_globals.h"

extern "C" {
void BgField_ChangeModelMotion(BgField *bgField, int index, int motionId)
{
    char path[256];
    struct BgFieldModel *model = &((struct BgFieldModel *)bgField->models)[index];
    if (model && (model->flags & 1)) {
        memset(path, 0, 0xFF);
        sprintf(path, "field_new/%03d/%s", bgField->id, motionId);
        Motion_Release((Motion *)&model->motion);
        Motion_LoadFileMode4((Motion *)&model->motion, path);
        model->motionId = 0;
        Model_AddMotion((Model *)((char *)&model->model), (Motion *)((char *)&model->motion));
        Model_PlayMotion((Model *)((char *)&model->model), 0, 0, 1, 0, 0.0f);
    }
}
}
