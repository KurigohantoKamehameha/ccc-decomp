struct PMF { short d; short i; void *f; };
struct __attribute__((aligned(16))) P2 { float x, y; };
struct Color { int v; };
struct L { char p[96]; };
struct Part { const char *name; int id; };
struct Ind;
extern "C" { extern int D_08A29338; void Layout_Setup(L *, int, int, int, int, bool); void Layout_SetFlags(L *, int); int Layout_PlayMotion(L *, int, int, int); int Layout_IsMotionStop(L *); void Layout_SetPartNamed(L *, const char *, int); void Layout_Draw(L *); int Layout_FindPart(L *, const char *); void Layout_ShowPartNamed(L *, const char *, int); void Layout_GetPartPos(L *, int, P2 *); Color Layout_GetPartColorNamed(L *, const char *); void Layout_DrawText(L *, P2 *, P2 *, const char *, Color, int, int); void Layout_SetPartColor(Ind *, int, Color); void func_088B81F8(L *, int); void MenuIndicator_Init(Ind *); void MenuIndicator_Draw(Ind *); void func_088B7D88(Ind *, int, Color); void func_088B7470(Ind *, P2 *); void func_088B8848(Ind *, int); int func_088B7218(L *, const char *, P2 *); void func_088B7AE0(L *, const char *, Color); void func_088B700C(L *, const char *, int, int); }
struct Ind { char p[0x24]; int n; char q[0x18]; P2 f40; char r[0x10]; void SetC(Color c) { for (int i = 0; i < n; i++) func_088B7D88(this, i, c); } void SetD(Color c) { for (int i = 0; i < n; i++) Layout_SetPartColor(this, i, c); } };
extern "C" { void *Mem_New(unsigned); void *func_088CD314(void *); }
struct Obj { char p[0x80]; Obj() { func_088CD314(this); } static void *operator new(unsigned n) { return Mem_New(n); } };
struct Info { int a, b, c, d, e, f; unsigned char g; Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {} };
struct SM { char p[16]; int v; Info m; };
struct C { char p[80]; L a, b; SM sm; Ind ind; char q[0x1AC - 0x1A0]; Obj *f1AC; char r[0x5E8 - 0x1B0]; char f5E8; };
struct Sv { char p[8]; int f8; char q[24]; int f24; };
extern "C" { extern Sv g_Save; extern const PMF D_089BCDA0; extern const char D_089BD0E4[], D_089BD0F0[], D_089BD0C8[], D_089BD0F8[], D_089BD100[], D_089BCF48[], D_089BCEE8[], D_089BCF00[], D_089BCF18[], D_089BCF30[], D_089BD108[], D_089BD110[]; void func_089A4900(SM *, int); void func_089A48C0(SM *, PMF, bool); }
extern "C" void func_088D0EC0(C *c)
{
    Info info = c->sm.m;
    switch (c->sm.v) {
    case 0: {
        P2 p;
        c->f1AC = new Obj;
        Layout_Setup(&c->a, 0x442, 0x442, 0x299, 0, true);
        Layout_PlayMotion(&c->a, 0, 1, 0);
        Part t[5] = { { D_089BD0E4, 0x134000C }, { D_089BD0F0, 0x134000C }, { D_089BD0C8, 0x134000C }, { D_089BD0F8, 0x1340011 }, { D_089BD100, 0x134000C } };
        for (int i = 0; i < sizeof(t) / sizeof(t[0]); i++) Layout_SetPartNamed(&c->a, t[i].name, t[i].id);
        Layout_SetPartNamed(&c->a, D_089BCF48, 0x2990001);
        if (g_Save.f8 == 1) {
            func_088B700C(&c->a, D_089BCEE8, 0x2990019, 5);
            func_088B700C(&c->a, D_089BCF00, 0x2990019, 3);
            func_088B700C(&c->a, D_089BCF00, 0x2990019, 5);
            func_088B700C(&c->a, D_089BCF18, 0x2990019, 4);
            func_088B700C(&c->a, D_089BCF30, 0x2990019, 2);
            func_088B700C(&c->a, D_089BCF48, 0x2990019, 3);
        }
        Layout_Setup(&c->b, 0x445, 0x442, 0x299, 0, true);
        switch (g_Save.f24) {
        case 0x11: Layout_SetPartNamed(&c->b, D_089BD108, 0x299003C); Layout_SetPartNamed(&c->b, D_089BD110, 0x299003D); break;
        case 0x12: Layout_SetPartNamed(&c->b, D_089BD108, 0x2990038); Layout_SetPartNamed(&c->b, D_089BD110, 0x2990039); break;
        case 0x13: Layout_SetPartNamed(&c->b, D_089BD108, 0x299003E); Layout_SetPartNamed(&c->b, D_089BD110, 0x299003F); break;
        case 0x14: Layout_SetPartNamed(&c->b, D_089BD108, 0x299003A); Layout_SetPartNamed(&c->b, D_089BD110, 0x299003B); break;
        }
        func_088B81F8(&c->b, 1);
        Layout_SetFlags(&c->b, D_08A29338);
        MenuIndicator_Init(&c->ind);
        Color k;
        k.v = 0;
        c->ind.SetC(k);
        p.x = 0.0f;
        p.y = 0.0f;
        func_088B7470(&c->ind, &p);
        func_088B8848(&c->ind, 0xE);
        func_089A4900(&c->sm, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&c->a)) {
            c->f5E8 = 1;
            func_089A48C0(&c->sm, D_089BCDA0, 0);
        }
        break;
    }
}