#include "game/model.h"
#include "game/field_obj.h"

struct __attribute__((aligned(16))) Vec3View {
    float x, y, z;

    Vec3View() {}

    Vec3View(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }

    Vec3View(const Vec3View &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct Handle {
    Model *model;
};

extern "C" void Model_BuildMatrix(Model *);

static inline void SetPos(Model *m, const Vec3View *v)
{
    if (v) {
        m->position.x = v->x;
        m->position.y = v->y;
        m->position.z = v->z;
    }
}

extern "C" void FieldObj_SetPos(FieldObj *fieldObj, Vec3View v)
{
    if (((Handle *)fieldObj->vars)->model) {
        (*(Vec3View *)&fieldObj->moveFrom) = (*(Vec3View *)&fieldObj->moveTo) = Vec3View(0.0f, 0.0f, 0.0f);
        fieldObj->moveTime = 0;
        fieldObj->moveDuration = 0;
        Model *m = ((Handle *)fieldObj->vars)->model;
        (*(Vec3View *)&fieldObj->position) = v;
        SetPos(m, &v);
        Model_BuildMatrix(m);
    }
}
