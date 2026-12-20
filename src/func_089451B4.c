#include "game/funcs.h"
#include "game/protos.h"
typedef struct V3 { float x, y, z; } V3;
typedef struct O { char p0[4]; signed char flags; char p5[3]; V3 scl; V3 pos; } O;
typedef struct K { char p0[8]; V3 pos; } K;
void func_089441E8(O *);
K *func_089441FC(int, int, void *);
void func_08944210(O *, int, int);
float func_08946CBC(void);
float func_08956110(int);
float func_08956118(int);
float func_08956120(int);
float func_08956128(int);
void func_08998824(V3 *, V3 *, V3 *);
void func_089451B4(O *o, int e, int each)
{
    K *k;
    func_089441E8(o);
    if (!e) return;
    k = func_089441FC(e, 0x14, 0);
    o->pos = k->pos;
    if (each) {
        if (func_08956120(e) < 0.0f && func_08956128(e) < 0.0f) {
            if (func_08956118(e) != 0.0f) {
                float s = 1.0f - func_08946CBC() * func_08956118(e);
                o->scl.z = s;
                o->scl.y = s;
                o->scl.x = s;
                func_08998824(&o->pos, &o->pos, &o->scl);
                o->flags |= 8;
            }
        } else if (func_08956118(e) != 0.0f || func_08956120(e) != 0.0f || func_08956128(e) != 0.0f) {
            o->scl.x = 1.0f - func_08946CBC() * func_08956118(e);
            o->scl.y = 1.0f - func_08946CBC() * func_08956120(e);
            o->scl.z = 1.0f - func_08946CBC() * func_08956128(e);
            func_08998824(&o->pos, &o->pos, &o->scl);
            o->flags |= 8;
        }
    }
    if (func_08956110(e) != 1.0f) {
        Vfpu_Vec3Scale(&o->pos, &o->pos, func_08956110(e));
        o->flags |= 4;
    }
    func_08944210(o, e, 0x14);
}
