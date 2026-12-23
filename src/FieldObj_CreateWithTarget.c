#include "game/vec.h"

typedef struct Obj { char p[0xDC]; void (*fn)(); int pE0; Vec2 *arg; } Obj;
Obj *func_08956708(int, int, void (*)());
void func_0895B1CC();
void func_0896D014();
void func_0896D030();
void FieldObj_ApplySpawnParams(Obj *);
Obj *FieldObj_CreateWithTarget(int kind, int mode, Vec2 *v)
{
    Obj *o = func_08956708(kind, 1, func_0895B1CC);
    if (o) {
        FieldObj_ApplySpawnParams(o);
        if (v->x != 0.0f || v->y != 0.0f) {
            switch (mode) {
            case 0:
                o->fn = func_0896D014;
                o->arg = v;
                break;
            case 1:
                o->fn = func_0896D030;
                o->arg = v;
                break;
            }
        }
    }
    return o;
}
