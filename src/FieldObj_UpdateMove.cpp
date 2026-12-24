#include "game/vec.h"
#include "game/field_obj.h"

struct M {
    char p[0x10];
    float x, y, z;
};

struct R1 {
    struct M *m;
};

extern "C" void Model_BuildMatrix(struct M *);

static inline void SetPos(struct M *m, struct Vec3WA *v)
{
    if (v) {
        m->x = v->x;
        m->y = v->y;
        m->z = v->z;
    }
    Model_BuildMatrix(m);
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" void FieldObj_UpdateMove(struct FieldObj *s)
{
    if (s->moveDuration) {
        if (s->moveTime != s->moveDuration) {
            struct Vec3WA v;
            v.x = s->moveFrom.x + (s->moveTo.x - s->moveFrom.x) / s->moveDuration * s->moveTime;
            v.y = s->moveFrom.y + (s->moveTo.y - s->moveFrom.y) / s->moveDuration * s->moveTime;
            v.z = s->moveFrom.z + (s->moveTo.z - s->moveFrom.z) / s->moveDuration * s->moveTime;
            s->position = v;
            if (((struct R1 *)s->vars) && ((struct R1 *)s->vars)->m) {
                struct Vec3WA *q = &s->position;
                SetPos(((struct R1 *)s->vars)->m, q);
            };
        }
        s->moveTime++;
        s->moveTime = Clamp(s->moveDuration, 0, s->moveTime);
    }
}
