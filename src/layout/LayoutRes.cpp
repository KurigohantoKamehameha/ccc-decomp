#include "game/layout_res.h"
#include "game/field_obj_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/layout_res_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
extern char Script_Dtor[];
void __vec_delete(void *, int, int, void *, int, int);
}

int LayoutRes_CenterScripts(int id)
{
    LayoutRes *res = LayoutRes_Find(id);
    if (res) {
        int i = 0;
        if (i < res->count) {
            do {
                Script *script = &res->scripts[i];
                if (script) {
                    Vec3A v;
                    v.x = g_ScreenCenter.x;
                    v.y = g_ScreenCenter.y;
                    v.z = g_ScreenCenter.z;
                    Mob_MoveRootParts(script, &v);
                }
                ++i;
            } while (i < res->count);
        }
        return 1;
    }
    return 0;
}

Script *LayoutRes_GetScript(int id, int bank, unsigned char reset, unsigned char copy)
{
    Script *script = LayoutRes_Get(id, copy != 0);
    if (!script)
        return 0;
    if (reset == 1)
        LayoutRes_CenterScripts(id);
    Mob_SetFrame(script, bank);
    return script;
}

int LayoutRes_InitTable(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        g_LayoutRes[i].id = -1;
        g_LayoutRes[i].count = 0;
        g_LayoutRes[i].used = 0;
        g_LayoutRes[i].scripts = 0;
        g_LayoutRes[i].partNames = 0;
        g_LayoutRes[i].vars = 0;
    }
    return 1;
}

void *LayoutRes_Load(const char *a, int id, void *b)
{
    int i;
    LayoutResEntry *e;
    for (i = 0, e = g_LayoutRes; i < 256; i++, e++) {
        if (e->scripts == 0)
            break;
        if (e->id == id)
            return 0;
    }
    if (i == 256)
        return 0;
    return (void *)LayoutRes_LoadScripts((void *)a, e, id, (int)b);
}

void LayoutRes_FreeSlot(int i)
{
    struct LayoutResEntry *r = &g_LayoutRes[i];
    if (r->scripts) {
        if (r->partNames) {
            Mem_FreeHeap3((void *)r->partNames);
            r->partNames = 0;
        }
        if (r->vars) {
            Mem_FreeHeap3((void *)r->vars);
            r->vars = 0;
        }
        Mem_FreeHeap3((void *)r->used);
        __vec_delete((void *)r->scripts, -1, 0xE0, Script_Dtor, 1, 0);
        r->used = 0;
        r->scripts = 0;
        r->id = -1;
        r->count = 0;
    }
}

void LayoutRes_Unload(int id)
{
    int i;
    LayoutResEntry *e;
    for (i = 0, e = g_LayoutRes; i < 256; i++, e++) {
        if (e->id == id && e->scripts != 0)
            break;
    }
    if (i != 256)
        LayoutRes_FreeSlot(i);
}

struct LayoutRes;

extern LayoutRes *LayoutRes_Find(int id)
{
    LayoutResEntry *e = g_LayoutRes;
    int i;
    for (i = 0; i < 256; i++, e++) {
        if (e->id == id && e->scripts != 0)
            break;
    }
    if (i == 256)
        return 0;
    return (LayoutRes *)e;
}

struct Script;

typedef struct El {
    char p[0x50];
    int reg0;
    int reg1;
    char q[0xE0 - 0x58];
} El;

typedef struct Res {
    int id;
    int count;
    int *used;
    El *scripts;
    int partNames;
    int vars;
} Res;

int LayoutRes_ReturnCopy(int id, Script *copy)
{
    int i;
    Res *r;
    i = 0;
    r = (Res *)g_LayoutRes;
    do {
        if (r->id == id && r->scripts != 0)
            break;
        i++;
        r++;
    } while (i < 0x100);
    if (i == 0x100)
        return;
    {
        int j = 0;
        int n = r->count;
        for (; j < n; j++) {
            if (&r->scripts[j] == (void *)copy) {
                r->used[j] = 0;
                r->scripts[j].reg0 = 0;
                r->scripts[j].reg1 = 0;
                break;
            }
        }
    }
}

typedef struct E {
    char pad[0x60];
    void *varBase;
    char pad2[0x20];
    int taskCount;
    char pad3[0x58];
} E;

int LayoutRes_CreateVars(LayoutRes *res)
{
    int i;
    if (((LayoutResEntry *)res)->vars)
        return 1;
    ((LayoutResEntry *)res)->vars = (int)Mem_NewArray(((E *)((LayoutResEntry *)res)->scripts)->taskCount * 4);
    if (((LayoutResEntry *)res)->vars == 0)
        return 0;
    memset((void *)((LayoutResEntry *)res)->vars, 0, ((E *)((LayoutResEntry *)res)->scripts)->taskCount * 4);
    ((E *)((LayoutResEntry *)res)->scripts)->varBase = (void *)((LayoutResEntry *)res)->vars;
    for (i = 1; i < ((LayoutResEntry *)res)->count; i++) {
        ((E *)((LayoutResEntry *)res)->scripts)[i].varBase = ((E *)((LayoutResEntry *)res)->scripts)[0].varBase;
    }
    return 1;
}
