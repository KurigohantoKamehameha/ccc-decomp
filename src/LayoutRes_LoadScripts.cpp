#include "game/script.h"

struct Inner8E4 {
    char pad0[0x30];
    int link;
    char pad34[0x1AC];
};
struct Mgr8E4 {
    int id;
    int count;
    void *used;
    Script *scripts;
    int partNames;
};
extern "C" struct {
    char pad0[0x8C];
    Mgr8E4 *extData;
} g_ScriptContext;

extern "C" void *__vec_new(void *, int, int, void *);
extern "C" void *Mem_NewArray(int);
extern "C" void *memset(void *, int, int);
extern "C" void *memcpy(void *, const void *, int);


extern "C" int LayoutRes_LoadScripts(void *file, Mgr8E4 *mgr, int a2, int n) {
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
    s[0].regs[5] = mgr->partNames;
    for (i = 1; i < n; i++) {
        Script_Update(&s[i], 0);
        s[i].regs[4] = 0;
        s[i].regs[5] = s[0].regs[5];
        s[i].flags |= 2;
    }
    for (i = 0; i < n; i++) {
        int j;
        for (j = 0; j < s[i].taskCount; j++) {
            ((Inner8E4 *)s[i].tasks)[j].link = -1;
        }
    }
    mgr->id = a2;
    mgr->used = buf;
    mgr->scripts = s;
    mgr->count = n;
    return 1;
}
