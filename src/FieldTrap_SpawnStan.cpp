#include "game/vec.h"

extern "C" {
typedef struct O {
    char p[0x1B8];
    void *owner;
} O;

typedef struct X {
    char p[0x14];
    int chara;
    char p18[0x3C - 0x18];
    unsigned int flags;
    char q[0xA20 - 0x40];
    Vec3W pos;
} X;

extern char *g_FieldObjLists[4];
extern char D_08A211A4[];
extern char D_08A211AC[];
int CharaId_GetBase(int);
int FieldObj_FindScriptEntry(int, const char *, int *, int *);
O *FieldObj_New(char *, int, int, Vec3W *, Vec4 *, Vec4 *, int, int);

void FieldTrap_SpawnStan(X *actor)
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
                o = FieldObj_New(g_FieldObjLists[1], a, b, &pos, &scale, &rot, 0, 0);
        } else {
            if (FieldObj_FindScriptEntry(-1, D_08A211AC, &a, &b))
                o = FieldObj_New(g_FieldObjLists[1], a, b, &pos, &scale, &rot, 0, 0);
        }
        if (o)
            o->owner = actor;
    }
}
}
