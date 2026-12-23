#include "game/script.h"

extern Script D_08B65670[];
void func_0893A9B0(Script *);

void func_088DD8A4(const char *path, int i)
{
    Script *s = &D_08B65670[i];
    if (!path) {
        if (!s->file) return;
        Script_PrepareSub(s, ((int *)s->base)[1]);
        Script_Update(s, 0);
        func_0893A9B0(s);
    } else {
        Script_LoadFile(s, path);
        s->exitCode = 0;
        Script_PrepareSub(s, ((int *)s->base)[0]);
        Script_Update(s, 0);
    }
}
