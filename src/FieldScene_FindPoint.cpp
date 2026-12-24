#include "game/field_scene.h"

extern "C" {
struct L {
    int n;
    int off[1];
};

int strcmp(const char *, const char *);

int FieldScene_FindPoint(struct FieldScene *o, char *name)
{
    struct L *l = (L *)o->pointNames;
    int i, n;
    if (!l)
        return 0;
    n = l->n;
    for (i = 0; i < n; i++) {
        int k = l->off[i];
        if (strcmp(name, o->script.base + k) == 0)
            return i;
    }
    return -1;
}
}
