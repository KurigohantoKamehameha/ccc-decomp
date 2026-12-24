#include "game/vec.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/model_funcs.h"

struct M {
    char p[0x10];
    float x, y, z;
};

struct R1 {
    struct M *m;
};

static inline void SetPos(struct M *m, struct Vec3WA *v)
{
    if (v) {
        m->x = v->x;
        m->y = v->y;
        m->z = v->z;
    }
    Model_BuildMatrix((Model *)m);
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void FieldObj_UpdateMove(FieldObj *fieldObj)
{
    if (fieldObj->moveDuration) {
        if (fieldObj->moveTime != fieldObj->moveDuration) {
            struct Vec3WA v;
            v.x = fieldObj->moveFrom.x + (fieldObj->moveTo.x - fieldObj->moveFrom.x) / fieldObj->moveDuration * fieldObj->moveTime;
            v.y = fieldObj->moveFrom.y + (fieldObj->moveTo.y - fieldObj->moveFrom.y) / fieldObj->moveDuration * fieldObj->moveTime;
            v.z = fieldObj->moveFrom.z + (fieldObj->moveTo.z - fieldObj->moveFrom.z) / fieldObj->moveDuration * fieldObj->moveTime;
            fieldObj->position = v;
            if (((struct R1 *)fieldObj->vars) && ((struct R1 *)fieldObj->vars)->m) {
                struct Vec3WA *q = &fieldObj->position;
                SetPos(((struct R1 *)fieldObj->vars)->m, q);
            };
        }
        fieldObj->moveTime++;
        fieldObj->moveTime = Clamp(fieldObj->moveDuration, 0, fieldObj->moveTime);
    }
}
