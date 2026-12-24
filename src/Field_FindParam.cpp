#include "game/field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Entry {
    int id;
    int data[30];
} Entry;

typedef struct Table {
    int count;
    int pad[3];
} Table;

extern Table *g_FieldParamTable;

int Field_FindParam(int id, Entry *out)
{
    Table *d020;
    int y40;
    Entry *e;
    if (!g_FieldParamTable) {
        return 0;
    }
    int i, n, r;
    d020 = g_FieldParamTable;
    r = 0;
    n = g_FieldParamTable->count;
    e = (Entry *)(1 + d020);
    for (i = 0; i < n; i++, e++) {
        if (e->id == id) {
            *out = *e;
            y40 = 1;
            r = y40;
            break;
        }
    }
    return r;
}
#ifdef __cplusplus
}
#endif
