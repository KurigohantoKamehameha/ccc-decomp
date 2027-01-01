#include "game/ref.h"
#include "game/addr.h"
#include "game/array_funcs.h"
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
                    Vec3A center;
                    center.x = g_ScreenCenter.x;
                    center.y = g_ScreenCenter.y;
                    center.z = g_ScreenCenter.z;
                    Mob_MoveRootParts(script, &center);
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

void *LayoutRes_Load(const char *file, int id, int count)
{
    int i;
    LayoutResEntry *entry;
    for (i = 0, entry = g_LayoutRes; i < 256; i++, entry++) {
        if (entry->scripts == 0)
            break;
        if (entry->id == id)
            return 0;
    }
    if (i == 256)
        return 0;
    return (void *)LayoutRes_LoadScripts((void *)file, entry, id, (int)count);
}

void LayoutRes_FreeSlot(int slot)
{
    struct LayoutResEntry *entry = &g_LayoutRes[slot];
    if (entry->scripts) {
        if (entry->partNames) {
            Mem_FreeHeap3(entry->partNames);
            entry->partNames = 0;
        }
        if (entry->vars) {
            Mem_FreeHeap3((void *)AS_POINTER(entry->vars));
            entry->vars = 0;
        }
        Mem_FreeHeap3((void *)AS_POINTER(entry->used));
        __vec_delete((void *)AS_POINTER(entry->scripts), -1, 0xE0, Script_Dtor, 1, 0);
        entry->used = 0;
        entry->scripts = 0;
        entry->id = -1;
        entry->count = 0;
    }
}

void LayoutRes_Unload(int id)
{
    int i;
    LayoutResEntry *entry;
    for (i = 0, entry = g_LayoutRes; i < 256; i++, entry++) {
        if (entry->id == id && entry->scripts != 0)
            break;
    }
    if (i != 256)
        LayoutRes_FreeSlot(i);
}

struct LayoutRes;

LayoutRes *LayoutRes_Find(int id)
{
    LayoutResEntry *entry = g_LayoutRes;
    int i;
    for (i = 0; i < 256; i++, entry++) {
        if (entry->id == id && entry->scripts != 0)
            break;
    }
    if (i == 256)
        return 0;
    return (LayoutRes *)entry;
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
    REF(int) used;
    REF(El) scripts;
    int partNames;
    int vars;
} Res;

void LayoutRes_ReturnCopy(int id, Script *copy)
{
    int i;
    Res *res;
    i = 0;
    res = (Res *)g_LayoutRes;
    do {
        if (res->id == id && res->scripts != 0)
            break;
        i++;
        res++;
    } while (i < 0x100);
    if (i == 0x100)
        return;
    {
        int j = 0;
        int count = res->count;
        for (; j < count; j++) {
            if (&res->scripts[j] == (void *)copy) {
                res->used[j] = 0;
                res->scripts[j].reg0 = 0;
                res->scripts[j].reg1 = 0;
                break;
            }
        }
    }
}

typedef struct E {
    char pad[0x60];
    REF(void) varBase;
    char pad2[0x20];
    int taskCount;
    char pad3[0x58];
} E;

int LayoutRes_CreateVars(LayoutRes *res)
{
    int i;
    if (res->vars)
        return 1;
    ((LayoutResEntry *)res)->vars =
        (Addr)Mem_NewArray(((E *)AS_POINTER(((LayoutResEntry *)res)->scripts))->taskCount * 4);
    if (((LayoutResEntry *)res)->vars == 0)
        return 0;
    memset((void *)AS_POINTER(((LayoutResEntry *)res)->vars), 0, res->scripts->taskCount * 4);
    ((E *)AS_POINTER(((LayoutResEntry *)res)->scripts))->varBase = (void *)AS_POINTER(((LayoutResEntry *)res)->vars);
    for (i = 1; i < res->count; i++) {
        ((E *)AS_POINTER(((LayoutResEntry *)res)->scripts))[i].varBase =
            ((E *)AS_POINTER(((LayoutResEntry *)res)->scripts))[0].varBase;
    }
    return 1;
}
