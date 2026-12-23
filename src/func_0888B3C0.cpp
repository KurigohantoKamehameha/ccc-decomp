#include "game/layout.h"

struct __attribute__((aligned(16))) Pos { float x, y; int z, w; Pos() {} Pos(float a, float b) { x = a; y = b; } Pos(const Pos &o) { x = o.x; y = o.y; } void Set(float a, float b) { x = a; y = b; } void Copy(const Pos &o) { x = o.x; y = o.y; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf0 { Pos pos; char p[0x10]; int color; int f24, f28; char q[0x10]; int f3C, f40; virtual void v0(); virtual void v1(); void SetPos(const Pos &p) { pos = p; } void Put(const Pos &p, int c) { pos = p; color = c; v1(); } };
struct Surf : Surf0 { };

struct Gauge { char p[0x40]; };
struct S { char p[0x120]; Layout l120, l180; Surf s1E0, s230, s280, s2D0, s320, s370; Gauge g3C0, g400, g440; char chunk[0xC]; int f48C; char q[0xC]; unsigned char f49C; };
struct R { int a, n, c; unsigned char ok, busy, x, y; };
struct Info;
struct Stat { char p[0x48]; int f48, f4C, f50, f54; };
struct Para { char p[0x12]; short f12, f14; };
struct Chara { char p[0x14]; int f14; char q[0xC50]; Para fC68; char r[0x1D4]; Stat fE54; };
struct Save { char p[0x24]; int f24; char q[0x34]; Chara f5C; };
extern "C" {
R func_088A3E14(void); void func_088A3D44(Info *, int);
extern Save g_Save;
extern const char *D_08A28B90, *D_08A28B94, *D_08A28B98, *D_08A28B9C, *D_08A28BA0, *D_08A28BA4, *D_08A28BA8, *D_08A28BAC, *D_08A28BB0, *D_08A28BB4, *D_08A28BB8, *D_08A28BBC, *D_08A28BC0, *D_08A28BC4;
extern const char D_089B7A84[1], D_089B7A90[1], D_089B7AA0[1], D_089B7AAC[1], D_089B7AB8[1], D_089B7AC4[1], D_089B7AD0[1];
extern int D_089B7B00[1], D_089B7B30[1];
void Layout_ShowPartNamed(Layout *, const char *, bool); int Layout_GetPartPriorityNamed(Layout *, const char *); void Layout_SetPartPriorityNamed(Layout *, const char *, int); void Layout_SetPartNamed(Layout *, const char *, int);
void MainMenu_DrawTextAtPart(S *, int, int, const char *); int Layout_FindPart(Layout *, const char *); Color Layout_GetPartColor(Layout *, int); void Layout_SetPartColor(Layout *, int, Color); int Flag_Get(int); void Layout_Draw(Layout *);
int func_088A2AE0(void); int func_088A2B1C(void); void Surface_SetResource(Surf *, int); void Layout_GetPartPos(Layout *, int, Pos *); Color Layout_GetPartColorNamed(Layout *, const char *); void Surface_Draw(Surf *);
int func_0888D020(void); int func_0888D05C(void); int func_0888D098(void); int func_088946E0(int); void Layout_SetPartOffsetNamed(Layout *, const char *, Pos *); const char *Chunk_Find(void *, int); void Layout_DrawText(Layout *, Pos *, Pos *, const char *, int, int, int);
void func_08894350(int *, Pos *, Pos *, int, int, int, int, int, int, bool, int);
void func_08878E78(Gauge *, float); void func_08878E44(Gauge *, Pos *); void func_08878E70(Gauge *, int); void func_08878EB0(Gauge *); void func_0888CF8C(void);
}
struct Info : R { Info() {} ~Info() { func_088A3D44(this, 2); } };
inline int Shade(Color &c) { return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000); }
inline int Alpha(int k) { return (k >> 24) & 0xFF; }
inline void SetFade(Surf &s, int k) { int a = Alpha(k); s.color = a << 24 | ((s.color >> 16) & 0xFF) << 16 | ((s.color >> 8) & 0xFF) << 8 | (s.color & 0xFF); }
extern "C" void func_0888B3C0(S *s)
{
    if (s->f49C == 1) {
        Info st;
        *(R *)&st = func_088A3E14();
        Layout *lay = &s->l180;
        Layout_ShowPartNamed(lay, D_089B7A84, false);
        Layout_ShowPartNamed(lay, D_089B7A90, false);
        Layout_ShowPartNamed(lay, D_089B7AA0, false);
        int ok = st.ok, busy = st.busy;
        Layout *l2 = &s->l120;
        if (ok == 1 && !busy) {
            int d = Layout_GetPartPriorityNamed(lay, D_08A28B90) + 1;
            Layout_SetPartPriorityNamed(lay, D_089B7A84, d);
            Layout_SetPartPriorityNamed(lay, D_089B7A90, d);
            Layout_SetPartPriorityNamed(lay, D_089B7AA0, d);
            Layout_ShowPartNamed(lay, D_089B7A90, true);
            Layout_ShowPartNamed(lay, D_089B7AA0, true);
            int n = st.n;
            switch (n) {
            case 0:
                Layout_SetPartNamed(lay, D_089B7AA0, 0x12C0035);
                break;
            case 1:
                Layout_SetPartNamed(lay, D_089B7AA0, 0x12C002D);
                break;
            case 2:
                Layout_SetPartNamed(lay, D_089B7AA0, 0x12C002E);
                break;
            case 3:
                Layout_SetPartNamed(lay, D_089B7AA0, 0x12C002F);
                Layout_ShowPartNamed(lay, D_089B7A84, true);
                break;
            }
            int a = st.a;
            int id = a + 1;
            switch (a) {
            case 7:
                id = 7;
                break;
            case 8:
                id = 8;
                break;
            case 6:
                switch (g_Save.f24) {
                case 0x11:
                    id = 10;
                    break;
                case 0x12:
                    id = 11;
                    break;
                case 0x13:
                    id = 12;
                    break;
                case 0x14:
                    id = 13;
                    break;
                }
                break;
            }
            id *= 10;
            int fb = 9;
            int t1 = n > 0 ? id : -1;
            int t2 = n >= 2 ? id + 1 : -1;
            int t3 = n >= 3 ? id + 2 : -1;
            MainMenu_DrawTextAtPart(s, t1, fb, D_089B7AAC);
            MainMenu_DrawTextAtPart(s, t2, fb, D_089B7AB8);
            MainMenu_DrawTextAtPart(s, t3, fb, D_089B7AC4);
        }
        {
            int part = Layout_FindPart(l2, D_089B7AD0);
            Color pc = Layout_GetPartColor(l2, part);
            if (Flag_Get(0x43)) {
                pc.rgba[0] = 0x1E;
                pc.rgba[1] = 0x5A;
                pc.rgba[2] = 0x52;
                Layout_SetPartColor(l2, part, pc);
            }
        }
        Layout_Draw(l2);
        if (ok == 1 && !busy) {
            Layout_Draw(lay);
            if (func_088A2AE0()) {
                Surface_SetResource(&s->s370, func_088A2B1C());
                int w = s->s370.f3C, h = s->s370.f40;
                Pos p;
                Layout_GetPartPos(lay, Layout_FindPart(lay, D_08A28B90), &p);
                p.x -= (float)(w >> 1);
                p.y -= (float)(h >> 1);
                s->s370.pos = p;
                s->s370.f28 = Layout_GetPartPriorityNamed(lay, D_08A28B90);
                Color c = Layout_GetPartColorNamed(lay, D_08A28B90);
                SetFade(s->s370, c.word);
                Surface_Draw(&s->s370);
            }
        }
        if (func_0888D020()) {
            Pos p;
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28B94), &p);
            Surface_SetResource(&s->s2D0, func_0888D05C());
            s->s2D0.pos = p;
            s->s2D0.f28 = Layout_GetPartPriorityNamed(l2, D_08A28B94);
            Color c = Layout_GetPartColorNamed(l2, D_08A28B98);
            s->s2D0.color = c.word;
            Surface_Draw(&s->s2D0);
            {
                Pos p;
                Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28B9C), &p);
                Surface_SetResource(&s->s320, func_0888D098());
                s->s320.pos = p;
                s->s320.f28 = Layout_GetPartPriorityNamed(l2, D_08A28B9C);
                Color c = Layout_GetPartColorNamed(l2, D_08A28BA0);
                s->s320.color = c.word;
                Surface_Draw(&s->s320);
            }
        }
        {
            Color c = Layout_GetPartColorNamed(l2, D_08A28BA4);
            int val = g_Save.f5C.f14;
            int n = func_088946E0(val);
            Pos size(19.0f, 19.0f);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BA4), &p);
            p.x -= (float)n * size.x - size.y;
            func_08894350(D_089B7B00, &size, &p, val, n - 1, 0, c.word, 1, 15, false, 0);
            Pos q((float) - n * 11.0f + 6.0f, 0.0f);
            Layout_SetPartOffsetNamed(l2, D_08A28BA8, &q);
        }
        {
            Color c = Layout_GetPartColorNamed(l2, D_08A28BAC);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BAC), &p);
            p.x -= 8.0f;
            Pos size(15.0f, 15.0f);
            int id = s->f48C;
            if (id == 1 && Flag_Get(0x43))
                id = 5;
            Layout_DrawText(l2, &p, &size, Chunk_Find(s->chunk, id), c.word, 0, 3);
        }
        Chara *ch = &g_Save.f5C;
        Stat *stat = &ch->fE54;
        Para *para = &ch->fC68;
        {
            int v1 = stat->f48, v2 = stat->f50;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BB0), &a);
            Pos b(a);
            Color c = Layout_GetPartColorNamed(l2, D_08A28BB0);
            t.x = a.x - 42.0f;
            t.y = a.y;
            s->s1E0.pos = t;
            s->s1E0.color = c.word;
            s->s1E0.v1();
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            func_08894350(D_089B7B30, &t, &a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            func_08894350(D_089B7B30, &t, &b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, D_08A28BB4, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BB4), &p);
            Color gc = Layout_GetPartColorNamed(l2, D_08A28BB4);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            func_08878E78(&s->g3C0, r);
            func_08878E44(&s->g3C0, &p);
            func_08878E70(&s->g3C0, gc.word);
            func_08878EB0(&s->g3C0);
        }
        {
            int v1 = stat->f4C, v2 = stat->f54;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BB8), &a);
            Pos b(a);
            Color c = Layout_GetPartColorNamed(l2, D_08A28BB8);
            t.x = a.x - 42.0f;
            t.y = a.y;
            s->s230.pos = t;
            s->s230.color = c.word;
            s->s230.v1();
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            func_08894350(D_089B7B30, &t, &a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            func_08894350(D_089B7B30, &t, &b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, D_08A28BBC, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BBC), &p);
            Color gc = Layout_GetPartColorNamed(l2, D_08A28BBC);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            func_08878E78(&s->g400, r);
            func_08878E44(&s->g400, &p);
            func_08878E70(&s->g400, gc.word);
            func_08878EB0(&s->g400);
        }
        {
            int v1 = para->f12, v2 = para->f14;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BC0), &a);
            Pos b(a);
            Color c = Layout_GetPartColorNamed(l2, D_08A28BC0);
            t.x = b.x - 42.0f;
            t.y = b.y;
            s->s280.pos = t;
            s->s280.color = c.word;
            s->s280.v1();
            func_088946E0(v1);
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            func_08894350(D_089B7B30, &t, &a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            func_088946E0(v2);
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            func_08894350(D_089B7B30, &t, &b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, D_08A28BC4, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, D_08A28BC4), &p);
            Color gc = Layout_GetPartColorNamed(l2, D_08A28BC4);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            func_08878E78(&s->g440, r);
            func_08878E44(&s->g440, &p);
            func_08878E70(&s->g440, gc.word);
            func_08878EB0(&s->g440);
        }
    }
    func_0888CF8C();
}
