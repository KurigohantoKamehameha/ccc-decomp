#include "game/vec.h"
#include "game/model.h"
struct __attribute__((aligned(16))) PosVec {
    float x, y, z;
    PosVec() {}
    PosVec(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Ent { char pad00[0xAC]; Vec3 pos; char padB8[0x28]; short id; char padE2[0xE]; };
struct List { int n; Ent *items; };
struct Cur { int f0; List *list; };

extern "C" void Vfpu_Vec3Sub(void *, const void *, const void *);

extern "C" Vec3 Model_GetBoneOffset(Model *o, int idx) {
    Vec3 r;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    if (!((List *)o->data) || idx < 0 || idx >= ((List *)o->data)->n || !((Cur *)o->baseModel)) return r;
    if (o->f13C != 1) {
        idx = 0;
    } else {
        Ent *e = &((List *)o->data)->items[idx];
        for (int i = 0; i < ((Cur *)o->baseModel)->list->n; i++) {
            if (e->id == ((Cur *)o->baseModel)->list->items[i].id) {
                Ent *f = &((Cur *)o->baseModel)->list->items[i];
                PosVec t;
                PosVec p(e->pos.x, e->pos.y, e->pos.z), q(f->pos.x, f->pos.y, f->pos.z), d;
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
