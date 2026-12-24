#include "game/bg_field.h"

extern "C" {
typedef struct Key {
    char p[0x1E0];
    int v;
    char q[0x6A4 - 0x1E4];
} Key;

typedef struct Own {
    char p[0x10];
    Key k[1];
} Own;

typedef struct Own6 {
    char p[0x6B4];
    int last;
} Own6;

extern void BgField_SetModelsColor(BgField *, int);

void BgField_StartBrighten(BgField *bgField, int n)
{
    Own *o = (Own *)bgField->models;
    if (o) {
        if (n == 0) {
            BgField_SetModelsColor(bgField, ((Own6 *)o)->last);
            return;
        }
        bgField->colorTime = 0;
        bgField->colorDuration = n;
        {
            Key *k = o->k;
            bgField->colorFrom = k->v;
        }
        bgField->colorTo = ((Own6 *)o)->last;
    }
}
}
