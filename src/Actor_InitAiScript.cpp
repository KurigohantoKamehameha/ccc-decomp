#include "game/script.h"

extern "C" {
extern int g_ArrayHeaderSize;
void *BgField_GetDesign(void);
int DesignData_FindScriptMarker(void *, int);
Script *Field_GetScript(void);
void *Heap3_NewArrayTagged(unsigned int, int);
void Actor_SetAiState(void *, int);
Script *__vec_new(int, int, int, Script *(*)(Script *));
}
extern "C" Script *func_0898854C(char *, int, int, Script *(*)(Script *), int);
struct A { char p[0x100]; Script main; char q[0x80]; Script own; char r[0x5FC]; int *f93C; char r2[0x1288]; int scriptMarker; char r3[0x16]; unsigned char pooled; };
inline Script *PoolA(A *s) { Script *r = 0; int n = s->own.subCount; int p = (int)Heap3_NewArrayTagged(n * 0xE0 + g_ArrayHeaderSize, 1);  if (p) { int zd = g_ArrayHeaderSize; r = func_0898854C((char *)(p + zd), n, 0xE0, Script_Init, 0); } return r; }
extern "C" void Actor_InitAiScript(A *actor)
{
    bool ok = false;
    int id = actor->scriptMarker, none = -1;
    Script *xev = &actor->own;
    if (id != none && BgField_GetDesign() && DesignData_FindScriptMarker(BgField_GetDesign(), actor->scriptMarker)) {
        *xev = *(Script *)Field_GetScript();
        int *base = 0;
        base = (int *)actor->own.base;
        actor->f93C = (int *)((char *)base + base[actor->scriptMarker + 2]);
        ok = true;
    }
    if (!ok) {
        *xev = actor->main;
        actor->f93C = (int *)(actor->own.base + *actor->f93C);
    }
    actor->own.exitCode = 0;
    actor->own.owner = xev;
    actor->own.subCount = 1;
    if (actor->pooled)
        actor->own.subs = PoolA(actor);
    else
        actor->own.subs = __vec_new(0, actor->own.subCount, 0xE0, Script_Init);
    for (int i = 0; i < actor->own.subCount; i++) {
        actor->own.subs[i].owner = xev;
        actor->own.subs[i].base = actor->own.base;
    }
    actor->own.flags |= 0x40;
    actor->own.flags |= 0x20;
    actor->own.flags |= 2;
    Actor_SetAiState(actor, 0);
}
