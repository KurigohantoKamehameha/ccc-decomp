#include "game/battle.h"

struct LocalLayout { int f[24]; };
struct LocalSurface { char p0[0x28]; int f28; char p2C[0xC]; int f38; char p3C[0x14]; };
struct A5 { int a, b, c, d, e; };
struct A3 { int a, b, c; };
struct A2 { unsigned char a; int b; };
struct S { LocalLayout l0, l1, l2, l3, l4, l5, l6, l7, l8, l9, l10, l11, l12; LocalSurface sf[7]; int f710[3]; unsigned char f71C; char p71D[0x23]; int f740; unsigned char f744, f745; int f748; char f74C[2][32], f78C[2][32]; unsigned char f7CC[5]; float f7D4[5]; char p7E8[4]; int f7EC; char p7F0[0x24]; unsigned char f814; int f818, f81C; char p820[0x18]; unsigned char f838; int f83C; char p840[0x1C]; int f85C; char p860[0xC]; int f86C, f870, f874; char p878[0x14]; int f88C, f890, f894; A5 f898[2]; A2 f8C0[6]; A3 f8F0[2]; char p908[4]; int f90C; unsigned char f910; char p911[0xF]; LocalLayout l920; char p980[0x150]; int fAD0, fAD4, fAD8; unsigned char fADC; int fAE0; unsigned char *P7() { return f7CC; } void Cz(int i) { *(i + f7CC) = 0; } void Cl(int i) { f7CC[i] = 0; } void Cm(int i) { f7D4[i] = 0.0f; f7CC[i] = 0; } };

extern "C" { int LayoutRes_Load(const char *, int, int); int ResTable_Add(const char *, int); int TexBank_Load(const char *, int, int); void FileBuf_Load(void *, const char *); void Layout_Setup(LocalLayout *, int, int, int, int, int); void Layout_SetFlags(LocalLayout *, int); int Layout_SetPartNamed(LocalLayout *, const char *, int); void func_088B8148(LocalLayout *, const char *, int); void Layout_ShowPartNamed(LocalLayout *, const char *, bool); void Surface_SetResource(LocalSurface *, int); void func_088B8848(LocalLayout *, int); void Layout_PlayMotion(LocalLayout *, int, int, int); void Layout_Update(LocalLayout *); int func_088B8908(LocalLayout *, int); int func_088256C0(int, int); void Layout_ShowPart(LocalLayout *, int, bool); void *memset(void *, int, unsigned int); int func_0884BA5C(void); void Layout_SetPart(LocalLayout *, int, int); void MenuIndicator_Init(LocalLayout *); void func_088B81F8(LocalLayout *, int);
extern const char D_089B1714[1], D_089B171C[1], D_089B1728[1], D_089B1734[1], D_089B1780[1], D_089B178C[1], D_089B17F4[1], D_089B18E4[1], D_089B1928[1], D_089B1934[1], D_089B1958[1], D_089B1964[1], D_089B1974[1], D_089B1994[1], D_089B19BC[1], D_089B19DC[1], D_089B19FC[1], D_089B1A1C[1], D_089B1A3C[1], D_089B1A5C[1], D_089B1A80[1], D_089B1AA0[1], D_089B1AC0[1], D_089B1AE0[1], D_089B1B00[1], D_089B1B24[1], D_089B1B44[1], D_089B1B68[1], D_089B1B8C[1], D_089B1B9C[1], D_089B1BA8[1], D_089B1BB4[1], D_089B1BC0[1], D_089B1BD0[1], D_089B1BE0[1], D_089B1BF0[1], D_089B1C00[1], D_089B1C10[1], D_089B1C20[1], D_089B1C2C[1], D_089B1C38[1], D_089B1C44[1], D_089B1C50[1], D_089B1C5C[1], D_089B1C68[1], D_089B1C74[1], D_089B1C84[1], D_089B1C94[1], D_089B1CA4[1], D_089B1CB4[1], D_089B1CC4[1], D_089B1CD4[1], D_089B1CE4[1], D_089B1CF4[1], D_089B1D04[1], D_089B1D14[1], D_089B1D24[1], D_089B1D34[1], D_089B1D44[1], D_089B1D50[1], D_089B1D5C[1], D_089B1D68[1], D_089B1D78[1], D_089B1D84[1], D_089B1D90[1], D_089B1D9C[1], D_089B1DA8[1], D_089B1DB4[1], D_089B1DB8[1], D_089B1DBC[1], D_089B1DCC[1];
extern int D_08A285E8[5], D_08A2D690[5], D_08A29338, D_08A286A4; }
extern "C" void func_0885B2B8(S *s)
{
    LayoutRes_Load(D_089B1974, 0x7D0, 1);
    LayoutRes_Load(D_089B1994, 0x7D1, 1);
    LayoutRes_Load(D_089B19BC, 0x7D2, 1);
    LayoutRes_Load(D_089B19DC, 0x7D3, 1);
    LayoutRes_Load(D_089B19FC, 0x7D5, 1);
    LayoutRes_Load(D_089B1A1C, 0x7D6, 1);
    LayoutRes_Load(D_089B1A3C, 0x7D7, 1);
    LayoutRes_Load(D_089B1A5C, 0x7DB, 1);
    LayoutRes_Load(D_089B1A80, 0x7DC, 1);
    LayoutRes_Load(D_089B1AA0, 0x7DD, 1);
    ResTable_Add(D_089B1AC0, 0x7D0);
    TexBank_Load(D_089B1AE0, 0x1F4, 0);
    TexBank_Load(D_089B1B00, 0x1F9, 0);
    FileBuf_Load(s->f710, D_089B1B24);
    Battle *b = Battle_Get();
    if (b && b->fBC > 0)
    {
        LayoutRes_Load(D_089B1B44, 0x7D8, 1);
        TexBank_Load(D_089B1B68, 0x1F6, 0);
    }
    Layout_Setup(&s->l0, 0x7D0, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l1, 0x7D1, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l2, 0x7D2, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l3, 0x7D3, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l5, 0x7D5, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l6, 0x7D6, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l7, 0x7D7, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l10, 0x7DB, 0x7D0, 0x1F9, 1, 1);
    Layout_Setup(&s->l11, 0x7DC, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&s->l11, D_08A29338);
    Layout_Setup(&s->l12, 0x7DD, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&s->l12, D_08A29338);
    Layout_SetPartNamed(&s->l1, D_089B17F4, 0x1340011);
    func_088B8148(&s->l0, D_089B1B8C, 13);
    func_088B8148(&s->l0, D_089B1B9C, 14);
    func_088B8148(&s->l0, D_089B1BA8, 14);
    func_088B8148(&s->l0, D_089B1BB4, 14);
    func_088B8148(&s->l0, D_089B1BC0, 8);
    func_088B8148(&s->l0, D_089B1BD0, 8);
    func_088B8148(&s->l0, D_089B1BE0, 8);
    func_088B8148(&s->l0, D_089B1BF0, 8);
    func_088B8148(&s->l0, D_089B1C00, 8);
    func_088B8148(&s->l0, D_089B1C10, 8);
    func_088B8148(&s->l0, D_089B1C20, 8);
    func_088B8148(&s->l0, D_089B1C2C, 8);
    func_088B8148(&s->l0, D_089B1C38, 8);
    func_088B8148(&s->l0, D_089B1C44, 8);
    func_088B8148(&s->l0, D_089B1C50, 8);
    func_088B8148(&s->l0, D_089B1C5C, 8);
    func_088B8148(&s->l0, D_089B1C68, 7);
    Layout_ShowPartNamed(&s->l12, D_089B1780, false);
    Layout_ShowPartNamed(&s->l12, D_089B178C, false);
    Layout_ShowPartNamed(&s->l12, D_089B1928, false);
    Layout_ShowPartNamed(&s->l12, D_089B1934, false);
    Layout_ShowPartNamed(&s->l12, D_089B1958, false);
    Layout_ShowPartNamed(&s->l12, D_089B1964, false);
    for (int xi = 0; xi < 2; xi++)
    {
        LocalSurface *p = &s->sf[xi];
        p->f28 = 7;
        p->f38 = 1;
        Surface_SetResource(p, 0x1F40096);
    }
    if (b && b->fBC > 0)
    {
        Layout_Setup(&s->l8, 0x7D8, 0x7D0, 0x1F6, 1, 1);
        func_088B8848(&s->l8, 13);
        Layout_PlayMotion(&s->l8, 9, 1, 0);
        Layout_Update(&s->l8);
    }
    Layout_PlayMotion(&s->l1, 6, 1, 0);
    Layout_Update(&s->l1);
    for (int xi = 0; xi < 5; xi++)
        D_08A2D690[xi] = func_088B8908(&s->l0, D_08A285E8[xi]);
    s->f740 = -1;
    s->f71C = 0;
    s->f814 = 0;
    s->f745 = 0;
    s->f744 = 0;
    int xi = 0;
    while (xi < 5)
    {
        s->f7CC[xi] = 0;
        s->f7D4[xi] = 0.0f;
        xi++;
    }
    s->f7EC = 0;
    s->f748 = 0;
    s->f85C = -1;
    s->f90C = -1;
    s->f910 = 0;
    s->f83C = 0;
    s->fAD4 = 0;
    s->fAD8 = -1;
    s->fADC = 1;
    s->fAD0 = 0;
    s->f86C = -1;
    s->f870 = func_088256C0(0, 0);
    s->f874 = 0;
    Layout_ShowPart(&s->l0, D_08A2D690[0], false);
    Layout_ShowPart(&s->l0, D_08A2D690[1], false);
    Layout_ShowPart(&s->l0, D_08A2D690[2], false);
    s->f81C = 0;
    s->f818 = 0;
    s->f838 = 0;
    s->f88C = -1;
    s->f890 = 0;
    s->f894 = -1;
    for (int xi = 0; xi < 2; xi++)
    {
        memset(s->f74C[xi], 0, 32);
        memset(s->f78C[xi], 0, 32);
        s->f898[xi].b = -1;
        s->f898[xi].a = -1;
        s->f898[xi].c = 0;
        s->f898[xi].d = -1;
        s->f898[xi].e = 0;
        s->f8F0[xi].a = -1;
        s->f8F0[xi].c = 0;
        s->f8F0[xi].b = 0;
    }
    for (int xi = 0; xi < 6; xi++)
    {
        s->f8C0[xi].a = 0;
        s->f8C0[xi].b = 0;
    }
    Layout_ShowPart(&s->l0, 0x26, func_0884BA5C() == 0);
    Layout_SetPartNamed(&s->l0, D_089B1C74, 0x134000C);
    Layout_SetPartNamed(&s->l0, D_089B1B8C, 0x134000C);
    Layout_SetPartNamed(&s->l0, D_089B1C84, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1C94, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CA4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CB4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CC4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CD4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CE4, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1CF4, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D04, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D14, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D24, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D34, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D44, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D50, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D5C, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D68, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D78, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D84, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D90, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D9C, -1);
    Layout_SetPartNamed(&s->l0, D_089B1DA8, 0x134000C);
    Layout_SetPartNamed(&s->l1, D_089B1DB4, -1);
    Layout_SetPartNamed(&s->l1, D_089B1714, -1);
    Layout_SetPartNamed(&s->l1, D_089B171C, -1);
    Layout_SetPartNamed(&s->l1, D_089B1734, -1);
    Layout_SetPartNamed(&s->l1, D_089B1DB8, -1);
    Layout_SetPartNamed(&s->l1, D_089B1728, -1);
    Layout_SetPartNamed(&s->l1, D_089B18E4, 0x134000C);
    Layout_SetPartNamed(&s->l1, D_089B1C74, 0x134000C);
    Layout_SetPartNamed(&s->l1, D_089B1DBC, 0x134000C);
    Layout_SetPartNamed(&s->l1, D_089B1DCC, 0x1090000);
    Layout_SetPart(&s->l5, 3, 0x134000C);
    Layout_SetPartNamed(&s->l12, D_089B1DA8, 0x134000C);
    MenuIndicator_Init(&s->l920);
    func_088B81F8(&s->l920, 0);
    func_088B8848(&s->l920, 15);
    D_08A286A4 = -1;
    s->fAE0 = 0;
}
