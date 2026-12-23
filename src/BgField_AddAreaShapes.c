typedef struct X { char p[0x28]; int f28; unsigned int f2C; } X;
typedef struct O { char p[0x80]; void *f80; } O;
int DesignData_GetMarkerCount(void *);
X *DesignData_GetMarker(void *, int);
void AreaShape_Add(X *);
void BgField_AddAreaShapes(O *o)
{
    int n = DesignData_GetMarkerCount(o->f80);
    int i;
    for (i = 0; i < n; i++) {
        X *x = DesignData_GetMarker(o->f80, i);
        if (x->f2C & 0x840) continue;
        if ((short)(x->f28 & 0xFFFF) == -1) continue;
        AreaShape_Add(x);
    }
}
