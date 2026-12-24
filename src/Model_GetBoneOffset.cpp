#include "game/vec.h"
#include "game/model.h"
#include "game/model_data.h"

struct __attribute__((aligned(16))) PosVec {
    float x, y, z;

    PosVec() {}

    PosVec(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

extern "C" void Vfpu_Vec3Sub(void *, const void *, const void *);

extern "C" Vec3 Model_GetBoneOffset(Model *o, int idx)
{
    Vec3 r;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    if (!((ModelData *)o->data) || idx < 0 || idx >= ((ModelData *)o->data)->boneCount || !((Model *)o->baseModel))
        return r;
    if (o->useBoneOffsets != 1) {
        idx = 0;
    } else {
        ModelBone *e = &((ModelData *)o->data)->bones[idx];
        for (int i = 0; i < ((ModelData *)((Model *)o->baseModel)->data)->boneCount; i++) {
            if (e->id == ((ModelData *)((Model *)o->baseModel)->data)->bones[i].id) {
                ModelBone *f = &((ModelData *)((Model *)o->baseModel)->data)->bones[i];
                PosVec t;
                PosVec p(e->position.x, e->position.y, e->position.z), q(f->position.x, f->position.y, f->position.z),
                    d;
                Vfpu_Vec3Sub(&d, &p, &q);
                t.x = d.x;
                t.y = d.y;
                t.z = d.z;
                r = *(Vec3 *)&t;
                return r;
            }
        }
    }
    return r;
}
