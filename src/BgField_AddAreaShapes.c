#include "game/bg_field.h"

typedef struct X { char p[0x28]; int f28; unsigned int f2C; } X;

int DesignData_GetMarkerCount(void *);
X *DesignData_GetMarker(void *, int);
void AreaShape_Add(X *);
void BgField_AddAreaShapes(BgField *o)
{
    int n = DesignData_GetMarkerCount(o->design);
    int i;
    for (i = 0; i < n; i++) {
        X *x = DesignData_GetMarker(o->design, i);
        if (x->f2C & 0x840) continue;
        if ((short)(x->f28 & 0xFFFF) == -1) continue;
        AreaShape_Add(x);
    }
}
