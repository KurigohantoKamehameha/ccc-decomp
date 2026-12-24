#include "game/field_obj.h"
#include "game/vec.h"
#include "game/effect.h"

extern "C" {
int Field_HasFlag(int);
void Vfpu_Mat4Identity(Mat44A *);
void Model_GetBoneWorldMatrix(void *, int, Mat44A *);
Effect *EffectSystem_Create(int, int);
}

extern "C" void FieldObj_UpdateSinking(FieldObj *o)
{
    Mat44A m;
    void *mdl = o->model;
    int ids[3] = {5, 6, 7};
    int one[1] = {9};
    Vec3 a, b;
    int id, n;
    int *p;
    if (mdl && !Field_HasFlag(0x100)) {
        Vfpu_Mat4Identity(&m);
        switch (o->kind) {
        case 0x17:
            id = 0x222600B;
            Model_GetBoneWorldMatrix(mdl, 4, &m);
            p = ids;
            n = 3;
            break;
        case 0x18:
            id = 0x222600C;
            Model_GetBoneWorldMatrix(mdl, 9, &m);
            p = one;
            n = 1;
            break;
        default:
            return;
        }
        switch (o->state) {
        case 0:
            if (m.m[3][1] - o->position.y > 0.0f) {
                o->state = 1;
                if (o->kind == 0x18) {
                    for (int i = 0; i < n; i++) {
                        Effect *e = EffectSystem_Create(id, 1);
                        if (e) {
                            Model_GetBoneWorldMatrix(mdl, p[i], &m);
                            a.x = m.m[3][0];
                            a.y = o->position.y;
                            a.z = m.m[3][2];
                            e->position = a;
                        }
                    }
                }
            }
            break;
        case 1:
            if (m.m[3][1] - o->position.y < 0.0f) {
                o->state = 0;
                for (int i = 0; i < n; i++) {
                    Effect *e = EffectSystem_Create(id, 1);
                    if (e) {
                        Model_GetBoneWorldMatrix(mdl, p[i], &m);
                        b.x = m.m[3][0];
                        b.y = o->position.y;
                        b.z = m.m[3][2];
                        e->position = b;
                    }
                }
            }
            break;
        }
    }
}
