typedef struct M { int pad[2]; int f8; } M;
typedef struct E { unsigned int flags; char pad[0x10]; M *m; char pad2[0x150 - 0x18]; int f150; char pad3[0x6C0 - 0x154]; } E;
typedef struct Slot { int a, b; } Slot;
typedef struct O { int pad[2]; E *ent; char pad2[0x110 - 0xC]; Slot slot[5]; char pad3[0x174 - 0x138]; int f174; int f178; int pad4; int f180; unsigned char f184; } O;
void PaletteList_CopyFromTextures(Slot *, int, int, int);
void BgField_StartPaletteFade(O *o, int a, int b, int c)
{
    int i;
    for (i = 0; i < 5; i++) {
        E *e = &o->ent[i];
        if (e && (e->flags & 1)) {
            M *m = e->m;
            int x = e->f150;
            if (m == 0 || x == 0) continue;
            PaletteList_CopyFromTextures(&o->slot[i], x, m->f8, 0);
        }
    }
    o->f174 = a;
    o->f178 = b;
    o->f180 = c;
    o->f184 = 1;
}
