struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union Color { struct { unsigned char r, g, b, a; }; int v; };
extern "C" int func_08854B0C(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
struct Rect { float x, y, w, h; };
struct Battle { char p[0x48]; bool f48; char q[0x73]; int fBC; char r[0x28]; int fE8; };
struct S { char l0[0x300]; char l300[0xC0]; char l3C0[0x60]; char l420[0x60]; char l480[0x130]; char l5B0[0x30]; char l5E0[0x150]; const char *f730; int f734, f738, f73C, f740; bool f744, f745; char p[0xA6]; int f7EC; char q[0x24]; bool f814; char r[0x27]; int f83C; char t[0x294]; int fAD4, fAD8; bool fADC; };
extern "C" {
Battle *Battle_Get(void);
extern const char D_089B1854[1], D_089B1860[1], D_089B186C[1], D_089B1878[1];
extern const int D_089B182C[10];
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
bool func_0884BFF0(void);
void Layout_Draw(void *);
void func_0885C038(S *);
void func_0885DC4C(S *);
void func_08860F5C(S *);
void func_08858D4C(S *);
extern int D_08A29338;
void Layout_SetFlags(void *, int);
void func_08858138(S *);
void func_088585DC(S *);
void func_088589BC(S *);
void func_088587C0(S *);
void func_08859388(void);
void func_0885FFC0(S *);
void func_088BAA88(void *, Rect *);
void func_088BA9B8(void *);
extern P2 D_08B64F60;
int Text_Measure(const char *, int, int);
void Layout_DrawText(void *, P2 *, P2 *, const char *, int, int, int);
void PopupDialog_Draw(void *);
}
extern "C" void func_0885A5BC(S *s)
{
    Battle *b = Battle_Get();
    if (b && !b->f48)
        return;
    if (s->fADC) {
        if (b->fBC > 0) {
            int n = b->fBC - b->fE8;
            if (n >= 10)
                n = 9;
            else if (n < 0)
                n = 0;
            Layout_ShowPartNamed(s, D_089B1854, true);
            Layout_SetPartNamed(s, D_089B1854, D_089B182C[n]);
            Layout_ShowPartNamed(s, D_089B1860, false);
            Layout_ShowPartNamed(s, D_089B186C, false);
            Layout_SetPartNamed(s, D_089B1878, 0x1F400C0);
        } else {
            Layout_ShowPartNamed(s, D_089B1854, false);
            Layout_ShowPartNamed(s, D_089B1860, true);
            Layout_ShowPartNamed(s, D_089B186C, true);
            int n = b->fE8 + 1;
            if (n >= 100)
                n = 99;
            int hi = n / 10;
            n = n % 10;
            Layout_SetPartNamed(s, D_089B186C, D_089B182C[hi]);
            Layout_SetPartNamed(s, D_089B1860, D_089B182C[n]);
            Layout_SetPartNamed(s, D_089B1878, 0x1F400BF);
        }
    } else {
        Layout_ShowPartNamed(s, D_089B1854, true);
        Layout_ShowPartNamed(s, D_089B1860, false);
        Layout_ShowPartNamed(s, D_089B186C, false);
        Layout_SetPartNamed(s, D_089B1878, 0x1F400BE);
    }
    int vis = 1;
    if (s->f740 == -1)
        vis = 0;
    else {
        if (func_0884BFF0() && s->f83C == 0)
            Layout_Draw(s->l300);
        func_0885C038(s);
        func_0885DC4C(s);
    }
    if (s->f745)
        func_08860F5C(s);
    else {
        if (s->fAD8 != -1) {
            int al = 255;
            if (s->fAD8 == 0) {
                al = ((s->fAD4 - 1) * s->fAD4 / 2) * 255 / 15;
            }
            unsigned int col = (al << 24) | 0xFFFFFF;
            P2 at(145.0f, 256.0f);
            P2 dum;
            func_08854B0C(at.x, at.y, 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1F400A4, 0, 12, true, true);
            func_08858D4C(s);
            Layout_SetFlags(s->l480, D_08A29338);
        }
        if (vis)
            func_08858138(s);
        if (s->f744)
            Layout_Draw(s);
        func_088585DC(s);
        func_088589BC(s);
        func_088587C0(s);
        if (s->f814)
            func_08859388();
        if (s->f7EC & 1)
            func_0885FFC0(s);
        if (s->f83C & 2)
            Layout_Draw(s->l3C0);
        Layout_Draw(s->l420);
        Layout_Draw(s->l480);
        if (s->f738 >= 0) {
            Rect r;
            r.x = 0.0f;
            r.y = 240.0f;
            r.w = 480.0f;
            r.h = 272.0f;
            func_088BAA88(s->l5B0, &r);
            func_088BA9B8(s->l5B0);
            P2 pos(240.0f, (r.y + r.h) * 0.5f);
            const char *text = s->f730;
            int w = Text_Measure(text, (int)D_08B64F60.x, -1);
            pos.x -= (float)(w >> 1);
            Layout_DrawText(s->l480, &pos, &D_08B64F60, text, -1, 0, 3);
        }
        PopupDialog_Draw(s->l5E0);
    }
}
