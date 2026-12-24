#include "game/script.h"
#include "game/vec.h"
#include "game/script_state.h"
#include "game/d_list_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/game_state_funcs.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"

extern "C" {
struct Obj8E0 {
    int f00;
    int speed;
    int f08;
    int f0C;
    int f10;
    int frameCode;
    char pad18[0x2C];
    char *scriptBase;
    int varCount;
    void *vars;
    char pad50[0x28];
    int subScriptCount;
    struct Script *subScripts;
    char pad80[0x54];
    struct Obj8E0 *owner;
    int fD8;
    int fDC;
    int kind;
    int scriptId;
    int id;
    int flags;
    int drawFlags;
    int linkId;
    int serial;
    int fFC;
    int hitParams[8];
    char pad120[0x40];
    int attachActorId;
    int attachBone;
    int model;
    int f16C;
    struct Vec3W position;
    struct Vec3W scale;
    struct Vec3W rotation;
    int shape;
    float radius;
    float drawDistance;
    float alpha;
    float alphaFrom;
    float alphaTo;
    int actor;
    char pad1BC[0x14];
    int fadeFrame;
    int fadeFrames;
    int f1D8;
    int collisionData;
    int collision;
    char pad1E4[0x4C];
    struct Obj8E0 *listNext;
    char pad234[0xC];
};

extern void *g_FieldObjPool;
extern struct Script g_FieldObjScripts[1];

Obj8E0 *FieldObj_New(Obj8E0 *a0, int a1, int a2, Vec3W *a3, Vec3W *t0, Vec3W *t1, int t2, int t3)
{
    struct Obj8E0 *o = (Obj8E0 *)FixedPool_Take(g_FieldObjPool);
    struct Script *subs;
    int i;
    if (o) {
        memset(o, 0, sizeof(struct Obj8E0));
        o->flags = t2;
        o->drawFlags = 0;
        o->kind = a2;
        o->scriptId = a1;
        o->id = -1;
        o->linkId = -1;
        o->serial = GameState_NextSerial();
        o->model = t3;
        o->hitParams[0] = -1;
        o->hitParams[1] = -1;
        o->hitParams[2] = -1;
        o->hitParams[3] = -1;
        o->hitParams[4] = -1;
        o->hitParams[5] = -1;
        o->hitParams[6] = -1;
        o->hitParams[7] = -1;
        o->attachActorId = -1;
        o->attachBone = -1;
        o->position = *a3;
        o->scale = *t0;
        o->rotation = *t1;
        o->shape = 0;
        o->scriptBase = g_FieldObjScripts[a1].base;
        o->owner = o;
        o->frameCode = 0;
        o->f10 = 0;
        o->drawDistance = 25.0f;
        o->alpha = 1.0f;
        o->alphaFrom = 0.0f;
        o->alphaTo = 0.0f;
        o->radius = 0.5f;
        o->actor = 0;
        o->fadeFrame = 0;
        o->fadeFrames = 0;
        o->collisionData = 0;
        o->collision = 0;
        subs = (struct Script *)(o + 1);
        o->subScripts = subs;
        o->subScriptCount = 2;
        o->speed = 0x100;
        for (i = 0; i < o->subScriptCount; i++) {
            o->subScripts[i].pc = 0;
            o->subScripts[i].owner = (Script *)o;
            o->subScripts[i].base = o->scriptBase;
            o->subScripts[i].frameCode = 0;
            o->subScripts[i].f10 = 0;
            o->subScripts[i].speed = 0x100;
        }
        {
            void *p4c = subs + 2;
            o->varCount = 8;
            o->vars = p4c;
        }
        Script_PrepareSub((Script *)o, (int)((void **)(o->scriptBase + 0xC))[a2]);
        if (!(t2 & 2)) {
            o->listNext = o;
            DList_InsertBefore((DListNode *)&a0->listNext, (DListNode *)&o->listNext);
        }
    }
    return o;
}
}
