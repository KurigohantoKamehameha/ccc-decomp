typedef struct Mdl { char m[0x240]; } Mdl;
typedef struct O { Mdl *mdl; char pad[0x6C]; char f70[0x494 - 0x70]; int n; } O;
int Model_GetTexture(void *, int);
void PaletteAnim_SetParams(void *, float, unsigned char, unsigned char, unsigned char, unsigned char);
void PaletteAnim_SetTexture(void *, int);
void Model_SetFlags(void *, int);
void FieldModel_SetPaletteAnim(O *o, int id, int r, int g, int b, int a, float t)
{
    int i;
    int k = Model_GetTexture(o->mdl, id);
    if (k == 0) return;
    PaletteAnim_SetParams(o->f70, t, r, g, b, a);
    PaletteAnim_SetTexture(o->f70, k);
    for (i = 0; i < o->n; i++) Model_SetFlags(&o->mdl[i], 0x1000);
}
