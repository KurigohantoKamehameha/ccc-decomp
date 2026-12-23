#include "game/script.h"

typedef unsigned int size_t;
extern "C" {
extern int g_ArrayHeaderSize;
void *BgField_GetDesign(void);
int DesignData_FindScriptMarker(void *, int);
Script *Field_GetScript(void);
void *Heap3_NewArrayTagged(size_t, int);
void Actor_SetAiState(void *, int);
Script *__vec_new(int, int, int, Script *(*)(Script *));
}
extern "C" Script *func_0898854C(char *, int, int, Script *(*)(Script *), int);
struct A { char p[0x100]; Script main; char q[0x80]; Script own; char r[0x5FC]; int *f93C; char r2[0x1288]; int id; char r3[0x16]; unsigned char pooled; };
inline Script *PoolA(A *s) { Script *r = 0; int n = s->own.subCount; int p = (int)Heap3_NewArrayTagged(n * 0xE0 + g_ArrayHeaderSize, 1);  if (p) { int zd = g_ArrayHeaderSize; r = func_0898854C((char *)(p + zd), n, 0xE0, Script_Init, 0); } return r; }
extern "C" void Actor_InitAiScript(A *s)
{
    bool ok = false;
    int id = s->id, none = -1;
    Script *xev = &s->own;
    if (id != none && BgField_GetDesign() && DesignData_FindScriptMarker(BgField_GetDesign(), s->id)) {
        *xev = *(Script *)Field_GetScript();
        int *base = 0;
        base = (int *)s->own.base;
        s->f93C = (int *)((char *)base + base[s->id + 2]);
        ok = true;
    }
    if (!ok) {
        *xev = s->main;
        s->f93C = (int *)(s->own.base + *s->f93C);
    }
    s->own.exitCode = 0;
    s->own.owner = xev;
    s->own.subCount = 1;
    if (s->pooled)
        s->own.subs = PoolA(s);
    else
        s->own.subs = __vec_new(0, s->own.subCount, 0xE0, Script_Init);
    for (int i = 0; i < s->own.subCount; i++) {
        s->own.subs[i].owner = xev;
        s->own.subs[i].base = s->own.base;
    }
    s->own.flags |= 0x40;
    s->own.flags |= 0x20;
    s->own.flags |= 2;
    Actor_SetAiState(s, 0);
}
