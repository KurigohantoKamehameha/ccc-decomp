#include "game/vec.h"
#include "game/layout.h"

union Color { struct { unsigned char r, g, b, a; }; unsigned int v; };
struct __attribute__((aligned(16))) A2 : Vec2 {};
struct Ent { int id, time, state; };
struct S { char p[0x480]; Layout l480; char pad4E0[0x3AC]; int f88C, f890, f894; char q[0x58]; Ent ent[2]; };
extern "C" {
extern const int D_089B1648[5];
extern const float D_089B165C[5];
extern const char D_089B1854[1], D_089B1F64[1], D_089B1F70[1], D_089B1940[1], D_089B17B0[1], D_089B1F7C[1], D_089B1F8C[1], D_089B194C[1], D_089B17BC[1];
int Layout_FindPart(void *, const char *);
Color Layout_GetPartColor(void *, int);
void func_088B8064(void *, int, Vec2 *);
void Layout_SetPartColor(void *, int, Color);
void Layout_SetPart(void *, int, int);
int func_0884BA5C(void);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_GetPartPos(void *, int, Vec2 *);
int func_08854B0C(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
}
extern "C" void func_0885DC4C(S *s)
{
    float ang = 0.0f;
    A2 sc; Color c; Color c0, c1;
    if (s->f894 != -1) {
        int tex = -1;
        if (s->f88C >= 7) tex = 0x1F400C3;
        else if (s->f88C > 0) tex = s->f88C + 0x1F4003D;
        int alpha = D_089B1648[s->f890];
        float k = D_089B165C[s->f890];
        int p = Layout_FindPart(s, D_089B1854);
        if (tex != -1) {
            c = Layout_GetPartColor(s, p);
            c.a = alpha;
            sc.x = k; sc.y = k;
            func_088B8064(s, p, &sc);
            Layout_SetPartColor(s, p, c);
            Layout_SetPart(s, p, tex);
        } else Layout_SetPart(s, p, 0x1F4003E);
    }
    for (int i = 0; i < 2; i++) {
        func_0884BA5C();
        int id = s->ent[i].id;
        if (id != -1) {
            int tl = 0, tr = 0;
            if (id == 0) { tl = 0x1F40012; tr = 0x1F40036; }
            else if (id == 1) { tl = 0x1F40013; tr = 0x1F40037; }
            else if (id == 2) { tl = 0x1F40014; tr = 0x1F40038; }
            else if (id == 3) { tl = 0x1F40011; tr = 0x1F40039; }
            else if (id == 4) { tl = 0x1F40005; tr = 0x1F4003A; }
            A2 p0, p1;
            p0.x = 0.0f; p0.y = 0.0f; p1.x = 0.0f; p1.y = 0.0f;
            int a, b, c, d; bool on = true;
            if (i == 0) {
                a = Layout_FindPart(&s->l480, D_089B1F64);
                b = Layout_FindPart(&s->l480, D_089B1F70);
                c = Layout_FindPart(&s->l480, D_089B1940);
                d = Layout_FindPart(&s->l480, D_089B1940);
                Layout_ShowPartNamed(&s->l480, D_089B17B0, false);
                Layout_ShowPartNamed(&s->l480, D_089B1940, false);
            } else {
                a = Layout_FindPart(&s->l480, D_089B1F7C);
                b = Layout_FindPart(&s->l480, D_089B1F8C);
                c = Layout_FindPart(&s->l480, D_089B194C);
                d = Layout_FindPart(&s->l480, D_089B194C);
                Layout_ShowPartNamed(&s->l480, D_089B17BC, false);
                Layout_ShowPartNamed(&s->l480, D_089B194C, false);
                on = false;
            }
            Layout_GetPartPos(&s->l480, a, &p0);
            Layout_GetPartPos(&s->l480, b, &p1);
            c0 = Layout_GetPartColor(&s->l480, c);
            c1 = Layout_GetPartColor(&s->l480, d);
            func_08854B0C(p1.x, p1.y, 1.0f, 1.0f, ang, c1.v, 0, 0, tl, 0, 12, 1, true);
            func_08854B0C(p0.x, p0.y, 1.0f, 1.0f, ang, c0.v, 0, 0, tr, 0, 12, on, true);
        }
    }
}
