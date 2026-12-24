#include "game/script.h"

extern "C" {
extern Script g_FieldObjScripts[];
void Script_Release(Script *);

void FieldObj_LoadScript(const char *path, int i)
{
    Script *s = &g_FieldObjScripts[i];
    if (!path) {
        if (!s->file)
            return;
        Script_PrepareSub(s, ((int *)s->base)[1]);
        Script_Update(s, 0);
        Script_Release(s);
    } else {
        Script_LoadFile(s, path);
        s->exitCode = 0;
        Script_PrepareSub(s, ((int *)s->base)[0]);
        Script_Update(s, 0);
    }
}
}
