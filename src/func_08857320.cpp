#include "game/save.h"
extern "C" {
struct Arg { int v[7]; };
struct Unit { int f0; };
struct Battle { char p[0xF4]; Unit *units[4]; };
struct Panel { unsigned char on; char p[0x1F]; };
struct S { char p[0x744]; unsigned char b744, b745; char q[6]; Panel a[2], b[2]; unsigned char b7CC_[0x40]; char r[8]; unsigned char b814; char t[0x2B]; int v[7]; int f85C, f860, f864, f868; char u[0xC]; int f878, f87C, f880, f884, f888; };
extern int g_Pad, D_08A286A4, D_08A286B4;
extern unsigned char D_08A286B1;
extern void *g_Sound;
void func_08856B94(S *, int, bool, int, int);
void func_0890E89C(int *);
Battle *Battle_Get(void);
int Chara_GetHp(int);
int Chara_GetMaxHp(int);
void func_08912388(void *, int, int);
void func_088BAA6C(void *);
void func_08857320(S *s, Arg arg)
{
    func_08856B94(s, -1, 1, 0, 1);
    s->b814 = 0;
    s->b744 = 0;
    s->b745 = 1;
    s->f868 = 0;
    *(Arg *)s->v = arg;
    s->f85C = 0;
    s->f864 = 0;
    *((char *)s + 0x7CC) = 0;
    *(float *)((char *)s + 0x7D4) = 0;
    for (int i = 0; i < 2; i++) {
        s->b[i].on = 0;
        s->a[i].on = 0;
    }
    g_Save.fCDC += s->v[1];
    func_0890E89C(&g_Pad);
    s->f860 = 0;
    D_08A286B1 = s->v[2] > 0;
    s->f878 = s->v[0];
    Battle *b = Battle_Get();
    if (!b) {
        Unit **units = b->units;
        s->f87C = Chara_GetHp(units[2]->f0);
        s->f880 = Chara_GetMaxHp(units[0]->f0);
        s->f884 = Chara_GetHp(units[0]->f0);
    }
    s->f888 = g_Save.fCCC;
    int w = -1;
    if (s->v[3] != -1 && s->v[4] != -1)
        w = 0;
    D_08A286B4 = w;
    if (D_08A286A4 != -1) {
        func_08912388(g_Sound, D_08A286A4, 5);
        D_08A286A4 = -1;
    }
    func_088BAA6C((char *)s + 0x580);
}
}
