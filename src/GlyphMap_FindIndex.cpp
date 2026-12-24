#include "game/glyph_map_funcs.h"

struct E {
    short id;
    short a, b;
};

struct T {
    int n;
    E e[1];
};

int GlyphMap_FindIndex(Font *a, short id)
{
    T *t = (T *)GlyphMap_GetTable((GlyphMap *)a);
    if (t) {
        int n = t->n;
        E *e = t->e;
        int i;
        for (i = 0; i < n; i++) {
            if (e[i].id == id)
                return i;
        }
    }
    return -1;
}
