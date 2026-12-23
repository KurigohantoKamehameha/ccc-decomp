struct  V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} };
struct Part { V pos; int f10; char p14[0xC]; int f20; int f24; int f28; unsigned char f2C, f2D; short f2E; };
struct Bind { short a, b; int c; void Clear() { a = -1; b = -1; c = -1; } };
struct Mob { int f0; void *f4; char p[0x1C]; int f24; };
struct Layout { int Frames() { if (mob) f28 = mob->f24; return 0; } void Set(int a, int b) { f10 = a; f14 = b; } Mob *mob; int f4, f8, fC, f10, f14, f18; Part *f1C; Bind *f20; int f24, f28; char p2C[0x24]; unsigned char f50; };
extern "C" {
void Layout_Release(Layout *); void *func_088B9964(int, int, unsigned char, unsigned char); bool func_088B9A04(Layout *, int, int); int func_088B9A70(Layout *, void *, int);
int Mob_GetPartCount(void *); int func_088B8228(Layout *); int Mob_GetPartImage(void *, int, int); void *__vec_new(void *, int, int, void *);
void LayoutPart_Ctor(void); void LayoutBind_Ctor(void);
void Layout_Setup(Layout *l, int id, int name, int n, unsigned char reset, unsigned char load)
{
    Layout_Release(l);
    void *res = func_088B9964(id, n, reset, load);
    if (!res)
        return;
    if (load == 1) {
        if (!(func_088B9A04(l, id, name)))
            return;
    } else {
        if (!(func_088B9A70(l, res, name)))
            return;
    }
    l->fC = id;
    l->fC = id;
    l->f10 = name;
    l->f14 = n;
    l->f50 = load;
    if (l->mob)
        l->f28 = l->mob->f24;
    l->f24 = Mob_GetPartCount(l->mob->f4);
    if (l->f24 <= 0)
        return;
    l->f1C = (Part *)__vec_new(0, l->f24, 0x30, (void *)LayoutPart_Ctor);
    if (l->f1C) {
        for (int i = 0; i < l->f24; i++) {
            l->f1C[i].f28 = 0x20;
            V z(0.0f, 0.0f, 0.0f);
            l->f1C[i].pos = z;
            l->f1C[i].f10 = Mob_GetPartImage(l->mob->f4, i, func_088B8228(l));
            l->f1C[i].f20 = 0;
            l->f1C[i].f2C = 0xFF;
            l->f1C[i].f2D = 0;
        }
    }
    l->f20 = (Bind *)__vec_new(0, l->f24, 8, (void *)LayoutBind_Ctor);
    if (l->f20) {
        for (int i = 0; l->f24 > i; ++i) {
            Bind *b = l->f20 + i;
            b->a = -1;
            b->c = b->b = -1;
        }
    }
}
}
