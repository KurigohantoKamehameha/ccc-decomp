typedef struct O {
    char list[0x44];
    void *vt;
    int f48, f4C, f50, f54, f58, f5C;
    char pad[0x70 - 0x60];
    int f70, f74, f78;
    char pad1[4];
    char script[0xE0];
    int f160, f164;
    int a[4];
    int b[4];
    int c[4];
    int d[4];
    int e[4];
    int f[4];
    int f1C8, f1CC, f1D0, f1D4, f1D8;
    int g[4];
    int f1EC;
    unsigned char f1F0, f1F1;
    char pad2[2];
    int f1F4, f1F8, f1FC;
    unsigned char f200;
} O;
extern void *D_08A2D3A0[];
int List_Init(void *, int);
void Script_Init(void *);
O *FieldScene_Ctor(O *o, unsigned char k)
{
    int i;
    List_Init(o, 0);
    o->vt = D_08A2D3A0;
    o->f48 = 0;
    o->f4C = 0;
    o->f50 = -1;
    o->f54 = 0;
    o->f58 = 0;
    o->f5C = 0;
    o->f70 = -1;
    o->f74 = 0;
    o->f78 = 0;
    Script_Init(o->script);
    o->f1D0 = 0;
    o->f1D4 = 0;
    o->f1D8 = 0;
    o->f160 = -1;
    o->f164 = 0;
    for (i = 0; i < 4; i++) {
        o->a[i] = -1;
        o->b[i] = -1;
        o->g[i] = 0;
        o->d[i] = -1;
        o->e[i] = 1;
        o->f[i] = -1;
        o->c[i] = 0;
    }
    o->f1C8 = 0x82;
    o->f1CC = 0;
    o->f1EC = 0;
    o->f1F0 = k;
    o->f1F1 = 0;
    o->f1F4 = 0;
    o->f1F8 = 0;
    o->f1FC = 0;
    o->f200 = 0;
    return o;
}
