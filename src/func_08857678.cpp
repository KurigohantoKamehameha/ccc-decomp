struct __attribute__((aligned(16))) Pt { float x, y; };
struct Layout { char p0[0x40]; Pt f40; char p50[0x10]; };
struct Marker { unsigned char f0; void On(int v) { f0 = v; } int f4, f8, fC, f10, f14; char p[8]; };
struct S { char p[0x240]; Layout l[2]; char q[0x44C]; Marker a[2]; Marker m[2]; };
extern "C" { void Layout_PlayMotion(Layout *, int, int, int); Pt func_0885796C(S *, Marker *); void func_088560B4(Layout *, int, int); void Layout_ShowPart(Layout *, int, void *); void func_088561FC(Layout *, int); }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline void On(Marker &m) { m.f0 = 1; }
extern "C" void func_08857678(S *s, int idx, int cur, int max, int x, int y, int z, int show)
{
    bool valid = (cur & max) > -1;
    if (valid | show) {
        int v = max;
        if (cur >= 0)
            v = cur;
        int next = -1;
        if ((max | cur) >= 0)
            next = max;
        int value = Clamp(v, 0, 99999);
        bool side = idx != 0 && idx != 2;
        Layout *l = &s->l[side];
        Layout_PlayMotion(l, 4, 1, 0);
        int col = 0x1090016;
        int on = 1;
        if (cur >= 0)
            col = 0x109000C;
        s->m[side].f0 = on;
        s->m[side].f4 = idx;
        s->m[side].f8 = x;
        s->m[side].fC = y;
        s->m[side].f10 = z;
        s->m[side].f14 = next;
        Pt q = func_0885796C(s, &s->m[side]);
        l->f40 = q;
        if (valid)
            func_088560B4(l, value, col);
        else
            for (int j = 0; j < 5; j++)
                Layout_ShowPart(l, 4 - j, 0);
        func_088561FC(l, show);
    }
}
