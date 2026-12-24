#include "game/vec.h"
#include "game/field_obj_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
typedef struct O {
    char p[0x1B8];
    void *owner;
} O;

typedef struct X {
    char p[0x3C];
    unsigned int flags;
    char q[0xA20 - 0x40];
    Vec3W pos;
} X;

extern char D_08A211BC[];

void FieldTrap_SpawnStanTrap(Actor *actor)
{
    O *o;
    o = 0;
    if (!(((X *)actor)->flags & 0x8000)) {
        Vec3W pos = ((X *)actor)->pos;
        Vec4 scale;
        Vec4 rot;
        int a, b;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        if (FieldObj_FindScriptEntry(-1, D_08A211BC, &a, &b))
            o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
        if (o)
            o->owner = (X *)actor;
    }
}
}
