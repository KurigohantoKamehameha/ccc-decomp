#include "game/field_obj.h"
#include "game/vec.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

void FieldObj_UpdateSinking(FieldObj *fieldObj)
{
    Mat44A m;
    void *mdl = fieldObj->model;
    int ids[3] = {5, 6, 7};
    int one[1] = {9};
    Vec3 a, b;
    int id, n;
    int *p;
    if (mdl && !Field_HasFlag(0x100)) {
        Vfpu_Mat4Identity(&m);
        switch (fieldObj->kind) {
        case 0x17:
            id = 0x222600B;
            Model_GetBoneWorldMatrix((Model *)mdl, (void *)4, &m);
            p = ids;
            n = 3;
            break;
        case 0x18:
            id = 0x222600C;
            Model_GetBoneWorldMatrix((Model *)mdl, (void *)9, &m);
            p = one;
            n = 1;
            break;
        default:
            return;
        }
        switch (fieldObj->state) {
        case 0:
            if (m.m[3][1] - fieldObj->position.y > 0.0f) {
                fieldObj->state = 1;
                if (fieldObj->kind == 0x18) {
                    for (int i = 0; i < n; i++) {
                        Effect *e = EffectSystem_Create(id, 1);
                        if (e) {
                            Model_GetBoneWorldMatrix((Model *)mdl, (void *)p[i], &m);
                            a.x = m.m[3][0];
                            a.y = fieldObj->position.y;
                            a.z = m.m[3][2];
                            e->position = a;
                        }
                    }
                }
            }
            break;
        case 1:
            if (m.m[3][1] - fieldObj->position.y < 0.0f) {
                fieldObj->state = 0;
                for (int i = 0; i < n; i++) {
                    Effect *e = EffectSystem_Create(id, 1);
                    if (e) {
                        Model_GetBoneWorldMatrix((Model *)mdl, (void *)p[i], &m);
                        b.x = m.m[3][0];
                        b.y = fieldObj->position.y;
                        b.z = m.m[3][2];
                        e->position = b;
                    }
                }
            }
            break;
        }
    }
}
