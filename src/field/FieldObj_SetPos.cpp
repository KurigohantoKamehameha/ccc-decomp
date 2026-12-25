#include "game/model.h"
#include "game/field_obj.h"
#include "game/model_funcs.h"
#include "game/vec_copy.h"

struct Handle {
    Model *model;
};

static inline void SetPos(Model *m, const Pos3W *v)
{
    if (v) {
        m->position.x = v->x;
        m->position.y = v->y;
        m->position.z = v->z;
    }
}

extern "C" void FieldObj_SetPos(FieldObj *fieldObj, Pos3W v)
{
    if (((Handle *)fieldObj->vars)->model) {
        (*(Pos3W *)&fieldObj->moveFrom) = (*(Pos3W *)&fieldObj->moveTo) = Pos3W(0.0f, 0.0f, 0.0f);
        fieldObj->moveTime = 0;
        fieldObj->moveDuration = 0;
        Model *m = ((Handle *)fieldObj->vars)->model;
        (*(Pos3W *)&fieldObj->position) = v;
        SetPos(m, &v);
        Model_BuildMatrix(m);
    }
}
