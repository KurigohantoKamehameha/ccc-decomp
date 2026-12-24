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

extern void BgField_SetModelsColor(BgField *, int);

void BgField_StartDarken(BgField *p, int n)
{
    Own *o = (Own *)p->models;
    if (o) {
        if (n == 0) {
            BgField_SetModelsColor(p, 0xFF282828);
            return;
        }
        p->colorTime = 0;
        p->colorDuration = n;
        {
            Key *k = o->k;
            p->colorFrom = k->v;
        }
        p->colorTo = 0xFF282828;
    }
}
}
