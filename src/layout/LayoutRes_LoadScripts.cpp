#include "game/script_state.h"
#include "game/array_funcs.h"
#include "game/layout_res.h"
#include "game/script.h"
#include "game/render_task.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"

extern "C" struct {
    char pad0[0x8C];
    LayoutResEntry *extData;
} g_ScriptContext;

int LayoutRes_LoadScripts(void *file, LayoutResEntry *mgr, int id, int count)
{
    Script *script;
    void *buf;
    int i;
    g_ScriptContext.extData = mgr;
    script = (Script *)__vec_new(0, count, sizeof(Script), Script_Init);
    buf = Mem_NewArray(count * 4);
    memset(buf, 0, count * 4);
    mgr->partNames = 0;
    Script_LoadFile(script, (const char *)file);
    for (i = 1; i < count; i++) {
        memcpy(&script[i], &script[0], sizeof(Script));
        script[i].owner = &script[i];
    }
    Script_Update(&script[0], 0);
    script[0].regs[4] = 0;
    script[0].regs[5] = (int)mgr->partNames;
    for (i = 1; i < count; i++) {
        Script_Update(&script[i], 0);
        script[i].regs[4] = 0;
        script[i].regs[5] = script[0].regs[5];
        script[i].flags |= SCRIPT_KEEP_FILE;
    }
    for (i = 0; i < count; i++) {
        int j;
        for (j = 0; j < script[i].taskCount; j++) {
            (script[i].tasks)[j].link = -1;
        }
    }
    mgr->id = id;
    mgr->used = (int)buf;
    mgr->scripts = (int)script;
    mgr->count = count;
    return 1;
}
