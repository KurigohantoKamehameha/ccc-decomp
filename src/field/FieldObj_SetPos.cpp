#include "game/field_obj.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/vec_copy.h"

static inline void SetPos(Model *model, const Pos3W *v)
{
    if (v) {
        model->position.x = v->x;
        model->position.y = v->y;
        model->position.z = v->z;
    }
}

extern "C" void FieldObj_SetPos(FieldObj *fieldObj, Pos3W pos)
{
    if (*fieldObj->vars) {
        (*(Pos3W *)&fieldObj->moveFrom) = (*(Pos3W *)&fieldObj->moveTo) = Pos3W(0.0f, 0.0f, 0.0f);
        fieldObj->moveTime = 0;
        fieldObj->moveDuration = 0;
        Model *model = *fieldObj->vars;
        (*(Pos3W *)&fieldObj->position) = pos;
        SetPos(model, &pos);
        Model_BuildMatrix(model);
    }
}
