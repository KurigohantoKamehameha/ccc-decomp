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

extern "C" void *__vec_new(void *, int, int, void *);

int LayoutRes_LoadScripts(void *file, LayoutResEntry *mgr, int a2, int n)
{
    Script *s;
    void *buf;
    int i;
    g_ScriptContext.extData = mgr;
    s = (Script *)__vec_new(0, n, sizeof(Script), (void *)Script_Init);
    buf = Mem_NewArray(n * 4);
    memset(buf, 0, n * 4);
    mgr->partNames = 0;
    Script_LoadFile(s, (const char *)file);
    for (i = 1; i < n; i++) {
        memcpy(&s[i], &s[0], sizeof(Script));
        s[i].owner = &s[i];
    }
    Script_Update(&s[0], 0);
    s[0].regs[4] = 0;
    s[0].regs[5] = (int)mgr->partNames;
    for (i = 1; i < n; i++) {
        Script_Update(&s[i], 0);
        s[i].regs[4] = 0;
        s[i].regs[5] = s[0].regs[5];
        s[i].flags |= 2;
    }
    for (i = 0; i < n; i++) {
        int j;
        for (j = 0; j < s[i].taskCount; j++) {
            ((RenderTask *)s[i].tasks)[j].link = -1;
        }
    }
    mgr->id = a2;
    mgr->used = (int)buf;
    mgr->scripts = (int)s;
    mgr->count = n;
    return 1;
}
