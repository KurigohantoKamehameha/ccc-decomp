#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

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

void BgField_StartDarken(BgField *bgField, int n)
{
    Own *o = (Own *)bgField->models;
    if (o) {
        if (n == 0) {
            BgField_SetModelsColor(bgField, 0xFF282828);
            return;
        }
        bgField->colorTime = 0;
        bgField->colorDuration = n;
        {
            Key *k = o->k;
            bgField->colorFrom = k->v;
        }
        bgField->colorTo = 0xFF282828;
    }
}
}
