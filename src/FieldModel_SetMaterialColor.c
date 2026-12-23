typedef struct Mdl { char m[0x240]; } Mdl;
typedef struct O { Mdl *mdl; char pad[0x6C]; char f70[0x494 - 0x70]; int n; } O;
int func_088FD5D4(void *, int);
void func_088E3D94(void *, float, unsigned char, unsigned char, unsigned char, unsigned char);
void func_088E3C04(void *, int);
void func_088FDA80(void *, int);
void FieldModel_SetMaterialColor(O *o, int id, int r, int g, int b, int a, float t)
{
    int i;
    int k = func_088FD5D4(o->mdl, id);
    if (k == 0) return;
    func_088E3D94(o->f70, t, r, g, b, a);
    func_088E3C04(o->f70, k);
    for (i = 0; i < o->n; i++) func_088FDA80(&o->mdl[i], 0x1000);
}
