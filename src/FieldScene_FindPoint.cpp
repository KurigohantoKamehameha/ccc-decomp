#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
struct L {
    int n;
    int off[1];
};

int FieldScene_FindPoint(FieldScene *fieldScene, char *name)
{
    struct L *l = (L *)fieldScene->pointNames;
    int i, n;
    if (!l)
        return 0;
    n = l->n;
    for (i = 0; i < n; i++) {
        int k = l->off[i];
        if (strcmp(name, fieldScene->script.base + k) == 0)
            return i;
    }
    return -1;
}
}
