#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/script.h"
#include "game/vec.h"
#include "game/field_obj.h"
struct Sub168 {
    char pad[0x40];
    struct Mat44A mat;
};

struct GlobalD {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    struct FieldObj *f18;
};

extern struct GlobalD g_ScriptContext;
void *Actor_FindById(void);
int Actor_GetBoneMatrix(void *, int, struct Mat44A *);
int FieldObj_Update(struct FieldObj *s) {
    int res;
    if ((s->flags & 0x10) && !(g_GameState.flags & 0x10)) {
        return 1;
    }
    g_ScriptContext.f18 = s;
    g_ScriptContext.fC = s->f1B8;
    res = Script_Update((Script *)s, 0);
    if (s->attachActorId >= 0) {
        void *p = Actor_FindById();
        if (p) {
            struct Mat44A mat;
            if (Actor_GetBoneMatrix(p, s->attachBone, &mat)) {
                struct Sub168 *sub = s->model;
                if (sub) {
                    struct Vec4A sc;
                    struct Mat44A m2;
                    struct Vec4A *psc = &sc;
                    sc.x = 10.0f;
                    sc.y = 10.0f;
                    sc.z = 10.0f;
                    sc.w = 10.0f;
                    Vfpu_Mat4Identity(&m2);
                    m2.m[0][0] = sc.x;
                    m2.m[1][1] = sc.y;
                    m2.m[2][2] = sc.z;
                    Vfpu_Mat4Mul(&mat, &mat, &m2);
                    sub->mat = mat;
                }
            }
        }
    }
    return res;
}
