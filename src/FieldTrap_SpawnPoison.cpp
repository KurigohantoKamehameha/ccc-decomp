#include "game/vec.h"
struct Actor;

extern "C" {
typedef struct O {
    char p[0x1B8];
    void *owner;
} O;

typedef struct X {
    char p[0xA20];
    Vec3W pos;
} X;

extern char *g_FieldObjLists[4];
extern char D_08A211B4[];
int FieldObj_FindScriptEntry(int, const char *, int *, int *);
O *FieldObj_New(char *, int, int, Vec3W *, Vec4 *, Vec4 *, int, int);

void FieldTrap_SpawnPoison(Actor *actor)
{
    Vec3W pos = ((X *)actor)->pos;
    Vec4 scale;
    Vec4 rot;
    int a, b;
    O *o;
    o = 0;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, D_08A211B4, &a, &b))
        o = FieldObj_New(g_FieldObjLists[1], a, b, &pos, &scale, &rot, 0, 0);
    if (o)
        o->owner = (X *)actor;
}
}
