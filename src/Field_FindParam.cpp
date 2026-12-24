#include "game/field_funcs.h"
#include "game/field_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct FieldView {
    int id;
    int data[30];
} FieldView;

typedef struct Table {
    int count;
    int pad[3];
} Table;

int Field_FindParam(int id, FieldView *out)
{
    Table *d020;
    int y40;
    FieldView *e;
    if (!(*(Table * *)&g_FieldParamTable)) {
        return 0;
    }
    int i, n, r;
    d020 = (*(Table * *)&g_FieldParamTable);
    r = 0;
    n = (*(Table * *)&g_FieldParamTable)->count;
    e = (FieldView *)(1 + d020);
    for (i = 0; i < n; i++, e++) {
        if (e->id == id) {
            *((FieldView *)out) = *e;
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
