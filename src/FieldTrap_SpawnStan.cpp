#include "game/vec.h"
#include "game/chara_id_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
typedef struct O {
    char p[0x1B8];
    void *owner;
} O;

typedef struct Actor {
    char p[0x14];
    int chara;
    char p18[0x3C - 0x18];
    unsigned int flags;
    char q[0xA20 - 0x40];
    Vec3W pos;
} Actor;

extern char D_08A211A4[];
extern char D_08A211AC[];

void FieldTrap_SpawnStan(Actor *actor)
{
    O *o;
    o = 0;
    if (!(actor->flags & 0x8000)) {
        Vec3W pos = actor->pos;
        Vec4 scale;
        Vec4 rot;
        int a, b;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        if (CharaId_GetBase(actor->chara) == 0x61) {
            if (FieldObj_FindScriptEntry(-1, D_08A211A4, &a, &b))
                o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
        } else {
            if (FieldObj_FindScriptEntry(-1, D_08A211AC, &a, &b))
                o = (O *)FieldObj_New((Obj8E0 *)g_FieldObjLists[1], a, b, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
        }
        if (o)
            o->owner = actor;
    }
}
}
