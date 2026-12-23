#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) VZ : Vec2WA { VZ() { x = 0.0f; y = 0.0f; } VZ(float a, float b) { x = a; y = b; } };
struct __attribute__((aligned(16))) VN : Vec2WA { VN(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { Vec2WA pos; char p[0x10]; int color; char q[0x10]; int f34; char r[0x18]; };
struct Entry { int a, b; char name[4]; };
struct Sel { char p[0xC]; int fC; char q[0xC]; int f1C, f20; };
struct S { char p[0x2A0]; Layout lay; Surf a, b, c, d, e; char q[0x834]; Sel sel; };
extern const char *D_08A293D8, *D_08A2909C, *D_08A28F98, *D_08A28F9C, *D_08A290A0, *D_08A290A4, *D_08A290A8, *D_08A290B0, *D_08A290AC; extern Vec2WA D_08B64F60; extern int D_089BB8A4; extern unsigned int D_089BB8CC, D_089BB8C8;
Entry *func_088BC3FC(void); Entry *func_088BC424(void); int func_088BC09C(Entry *); void Layout_DrawTextNamed(Layout *, const char *, Vec2WA *, const char *, Vec2WA *, int, int, int, unsigned char); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, Vec2WA *); Color Layout_GetPartColorNamed(Layout *, const char *); void func_088B7E14(Layout *, const char *, Color); void *Actor_FindByKind(int); int Chara_GetHp(void *); void Shop_DrawCounter(S *, Vec2WA *, int, Color); int func_088BCD88(int, int, Entry **, int *); int func_088BCA34(Entry *); int func_088BCA64(Entry *); int func_088BC524(Entry *);
}
inline void SetRgb(Color &c, int r, int g, int b) { c.rgba[0] = r; c.rgba[1] = g; c.rgba[2] = b; }
inline void Rgb(Color &c, unsigned int v) { SetRgb(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF); }
extern "C" void func_088AEFE0(S *s)
{
    Sel *sel = &s->sel;
    Entry *e1 = func_088BC3FC();
    Entry *e2 = func_088BC424();
    const char *n1 = e1 ? e1->name : D_08A293D8;
    const char *n2 = e2 ? e2->name : D_08A293D8;
    func_088BC09C(e1);
    func_088BC09C(e2);
    int cur = sel->fC;
    bool first = cur == 0;
    bool second = cur == 1;
    VZ p;
    Layout_DrawTextNamed(&s->lay, D_08A2909C, &D_08B64F60, n1, &p, 0, 3, first ? 0xFF48300D : -1, 1);
    p.y += 23.0f;
    Layout_DrawTextNamed(&s->lay, D_08A2909C, &D_08B64F60, n2, &p, 0, 3, second ? 0xFF48300D : -1, 1);
    if (first) {
        Color c = Layout_GetPartColorNamed(&s->lay, D_08A28F98);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        func_088B7E14(&s->lay, D_08A28F98, c);
    }
    if (second) {
        Color c = Layout_GetPartColorNamed(&s->lay, D_08A28F9C);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        func_088B7E14(&s->lay, D_08A28F9C, c);
    }
    VZ q;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_08A290A0), &q);
    Color cq = Layout_GetPartColorNamed(&s->lay, D_08A290A0);
    s->a.pos = q;
    s->a.color = cq.word;
    s->a.f34 &= ~D_089BB8A4;
    s->d.pos = q;
    s->d.color = cq.word;
    if (func_088BC3FC())
        s->d.f34 &= ~D_089BB8A4;
    q.y += 23.0f;
    s->b.pos = q;
    s->b.color = cq.word;
    s->b.f34 &= ~D_089BB8A4;
    s->e.pos = q;
    s->e.color = cq.word;
    if (func_088BC424())
        s->e.f34 &= ~D_089BB8A4;
    int hp = 0;
    void *actor = Actor_FindByKind(0);
    if (actor)
        hp = Chara_GetHp(actor);
    VZ r;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_08A290A4), &r);
    r.x -= 12.0f;
    Color cr = Layout_GetPartColorNamed(&s->lay, D_08A290A4);
    if (sel->fC == 0)
        Shop_DrawCounter(s, &r, hp, cr);
    else if (sel->fC == 1)
        Shop_DrawCounter(s, &r, hp, cr);
    VZ t;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_08A290A8), &t);
    t.x -= 12.0f;
    Color ct = Layout_GetPartColorNamed(&s->lay, D_08A290A8);
    Entry *e = 0;
    int qty = 0;
    func_088BCD88(sel->f1C, sel->f20, &e, &qty);
    if (e) {
        int n;
        if (sel->fC == 0)
            n = func_088BCA34(e);
        else
            n = func_088BCA64(e);
        if (!func_088BC524(e)) {
            if (n < hp)
                Rgb(ct, D_089BB8CC);
            else if (hp < n)
                Rgb(ct, D_089BB8C8);
        }
        Shop_DrawCounter(s, &t, n, ct);
    }
    {
        Entry *f = 0;
        int qty2 = 0;
        if (func_088BCD88(sel->f1C, sel->f20, &f, &qty2)) {
            VN u(-8.0f, 0.0f);
            Layout_DrawTextNamed(&s->lay, D_08A290B0, &D_08B64F60, f->name, &u, 0, 3, -1, 0);
            VZ w;
            Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_08A290AC), &w);
            Color cw = Layout_GetPartColorNamed(&s->lay, D_08A290AC);
            s->c.pos = w;
            s->c.color = cw.word;
            s->c.f34 &= ~D_089BB8A4;
        }
    }
}
