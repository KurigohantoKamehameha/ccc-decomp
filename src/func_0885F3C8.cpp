struct Color4 { unsigned char a, b, c, d; };
struct BarData { int a, b, c, d; float e, f, g, h, i, j; int k, l, m, n, o; union { int p; Color4 q; }; };
extern "C" void func_0889C980(void *, int);
extern "C" void func_0889CE90(BarData *, const BarData *);
struct __attribute__((aligned(16))) P2 { float x, y; };
struct Layout { char p[8]; int f8; char pC[0x54]; };
struct S { char p0[0x60]; Layout l60; char pC0[0x734]; int f7F4, f7F8[3], f804[3], f810; char p814[0x10C]; Layout l920; BarData bar; char p9C0[0x50]; BarData bars[3]; };
struct Unit { int f0; };
struct Item { int f0, f4; };
extern "C" void func_08856B94(int, int, int, int, int);
struct Battle { char p0[0xF4]; Unit *units[4]; int f104[6]; char p11C[0x2A]; unsigned char f146[6]; int f14C; char p150[4]; int f154; char p158[0x64]; int f1BC; char p1C0[0x3C]; int f1FC, f200, f204, f208, f20C; char p210[0x114]; int f324; char p328[0xB8]; int f3E0;
void Act(int t, int a, int b, int c) { int k = f324; f200 = t; f204 = a; f208 = b; f20C = c; f1FC = k; } void Add(int v) { f154 += v; } void SetF(int i, bool v) { f146[i] = v; } void SetG(unsigned int i, bool v) { f146[i] = v; } void Push(int kind, bool over) { ((unsigned char *)this)[f324 + 0x146] = over; f104[f324] = kind; if (++f324 >= 6) { f324 = 6; f14C = 0; func_08856B94(f3E0, 2, 1, 0, 1); } } };
struct Btn { int state, pressed; };
struct Pad { char p0[0x10]; Btn btn[16]; };
extern "C" {
extern void *g_Sound; extern Pad g_Pad; extern float D_08A286A8;
extern unsigned char D_08A2868C; struct G1 { unsigned char on; void Set() { on = 1; } void SetB(bool b) { on = b; } }; extern G1 D_08A286B0;
extern const char D_089B2010[1], D_089B201C[1];
Battle *Battle_Get(void); int Layout_IsMotionStop(Layout *); void Layout_PlayMotion(Layout *, int, int, int); void func_0890E89C(Pad *); void Sound_PlaySeIndex(void *, int, bool, bool, int, int);
void func_088B71E4(Layout *, int, P2 *); int func_08855420(int); void func_0889CAA4(BarData *, float, float, int, int, float, int, int); void func_0889CDE4(BarData *, const BarData *);
int func_088285D0(int, int, int, int); int func_088251EC(int, int, bool); short SkillData_Get04(int); int func_088505FC(int); int func_088343BC(Battle *, int, int); int func_0884B8E0(int); int BattleUnit_Hp(int); int func_0885605C(int); void func_08856B94(int, int, int, int, int);
int func_088286D4(int, int, int); int func_08825358(int, int, bool); int func_08806C18(int); int Flag_Get(int); Item *func_08804A78(int, int, int *); void func_08855740(int, int *, int *); int func_08855394(int);
void func_0889CCB0(BarData *); void func_0889CCF4(BarData *, int); void func_0889CCA4(BarData *); void func_0889CCBC(BarData *, int); void func_08856E4C(S *, bool); int Layout_SetPartNamed(Layout *, const char *, int); void Layout_Update(Layout *); void MenuIndicator_Update(Layout *); void func_0889CC00(BarData *);
}
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline Unit *At(Unit **p, int i) { return p[i]; }
inline int AtI(int *p, int i) { return p[i]; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void func_0885F3C8(S *s)
{
    D_08A286A8 = 0.0f;
    int n = s->f7F4;
    if (s->l60.f8 == 6)
    {
        if (Layout_IsMotionStop(&s->l60))
        {
            if (Hit(9))
            {
                Layout_PlayMotion(&s->l60, 7, 1, 0);
                func_0890E89C(&g_Pad);
                Play(5, true);
            }
            else
                if (Hit(5) || Hit(6) || Hit(4) || Hit(2))
                {
                    BarData *old = &s->bars[n];
                    if (Hit(5) || Hit(4))
                    {
                        if (--s->f7F4 < 0)
                            s->f7F4 = 2;
                    }
                    else
                        if (Hit(6) || Hit(2))
                        {
                            if (++s->f7F4 >= 3)
                                s->f7F4 = 0;
                        }
                    D_08A2868C = 0;
                    Play(15, false);
                    P2 p;
                    p.x = 0.0f;
                    p.y = s->f804[s->f7F4] * 21;
                    func_088B71E4(&s->l60, 2, &p);
                    if (!s->bars[s->f7F4].q.b)
                    {
                        BarData t, r;
                        func_0889CE90(&r, &s->bar);
                        t = r;
                        *old = t;
                        func_0889C980(&t, 2);
                        int c = func_08855420(s->f7F4);
                        func_0889CAA4(&s->bar, 126.0f, c * 21, 0xFF92C928, 0xFF293E00, c, 0, 14);
                    }
                    else
                    {
                        BarData t, r;
                        func_0889CE90(&r, &s->bar);
                        t = r;
                        *old = t;
                        func_0889C980(&t, 2);
                        func_0889CDE4(&s->bar, &s->bars[s->f7F4]);
                    }
                }
                else
                    if (Hit(8))
                    {
                        bool err = false, ok = false;
                        if (func_08855420(s->f7F4) > 0)
                        {
                            bool done = false;
                            if (s->f7F4 == 0)
                            {
                                Battle *b = Battle_Get();
                                if (b)
                                {
                                    Unit *u = At(b->units, 0);
                                    int id = func_088285D0(u->f0, s->f810, 1, 0);
                                    if (s->f7F8[s->f7F4] != -1 && id != -1)
                                    {
                                        bool over = false;
                                        int cost = func_088251EC(id, u->f0, false);
                                        int can = 1;
                                        if (SkillData_Get04(id) == 3)
                                            can = func_088505FC(0);
                                        if (can)
                                        {
                                            b->Add(-func_088343BC(b, 0, b->f324));
                                            if (func_0884B8E0(AtI(b->f104, b->f324)) && b->f1BC > 0)
                                                b->f1BC--;
                                        }
                                        if (BattleUnit_Hp(0) - cost < 0)
                                        {
                                            cost = 0;
                                            over = true;
                                        }
                                        if (can)
                                        {
                                            int kind = 0x20;
                                            if (SkillData_Get04(id) != 3)
                                                kind = func_0885605C(s->f810);
                                            b->Push(kind, over);
                                            done = true;
                                            b->Add(cost);
                                            D_08A286B0.on = 1;
                                            ok = true;
                                            if (SkillData_Get04(id) == 3)
                                                b->f1BC++;
                                        }
                                        else
                                        {
                                            err = true;
                                        }
                                    }
                                }
                            }
                            else
                                if (s->f7F4 == 1)
                                {
                                    Battle *b = Battle_Get();
                                    if (b)
                                    {
                                        Unit *u = At(b->units, 2);
                                        if (u)
                                        {
                                            int id = func_088286D4(u->f0, s->f7F8[s->f7F4], 0);
                                            if (id != -1 && func_08825358(id, u->f0, false) && !func_08806C18(id))
                                            {
                                                b->Act(1, -1, -1, id);
                                                done = true;
                                                ok = true;
                                            }
                                            else
                                            {
                                                err = true;
                                            }
                                        }
                                    }
                                }
                                else
                                    if (s->f7F4 == 2)
                                    {
                                        if (Flag_Get(0x42))
                                        {
                                            err = true;
                                        }
                                        else
                                        {
                                            Item *it = func_08804A78(s->f7F8[s->f7F4], 0, 0);
                                            if (it)
                                            {
                                                Battle *b = Battle_Get();
                                                if (b)
                                                    b->Act(0, it->f0, it->f4, -1);
                                                done = true;
                                                ok = true;
                                            }
                                        }
                                    }
                            if (done)
                            {
                                Layout_PlayMotion(&s->l60, 7, 1, 0);
                                func_0890E89C(&g_Pad);
                            }
                        }
                        else
                        {
                            err = true;
                        }
                        if (ok)
                            Play(3, true);
                        else
                            if (err)
                                Play(7, true);
                    }
                    else
                    {
                        int old = s->f7F8[s->f7F4];
                        func_08855740(s->f7F4, &s->f7F8[s->f7F4], &s->f804[s->f7F4]);
                        if (s->f7F4 == 0)
                        {
                            int rows = Clamp(func_08855394(0), 0, 6);
                            unsigned int bj = 0;
                            Unit *u = 0;
                            Battle *b = Battle_Get();
                            if (b)
                                u = At(b->units, 0);
                            const int act = u ? u->f0 : 0;
                            for (int i = 0; i < rows; bj++)
                            {
                                int top = s->f7F8[s->f7F4] - s->f804[s->f7F4];
                                int id = -1;
                                if (act)
                                    id = func_088285D0(act, top + bj, 1, 0);
                                if (id != -1)
                                {
                                    if (s->f804[s->f7F4] == i)
                                    {
                                        s->f810 = top + bj;
                                        break;
                                    }
                                    i += 1;
                                }
                            }
                        }
                        int last = func_08855420(s->f7F4) - 1;
                        int cur = s->f7F8[s->f7F4];
                        if (cur != old)
                        {
                            if (old < cur)
                            {
                                if (cur == last)
                                    func_0889CCB0(&s->bar);
                                else
                                    func_0889CCF4(&s->bar, 1);
                            }
                            else
                                if (cur == 0)
                                    func_0889CCA4(&s->bar);
                                else
                                    func_0889CCBC(&s->bar, 1);
                        }
                    }
        }
    }
    else
        if (s->l60.f8 == 7)
        {
            if (Layout_IsMotionStop(&s->l60))
            {
                func_08856E4C(s, false);
                for (int i = 0; i < 3; i++)
                    s->bars[i].q.b = 0;
            }
        }
    if (func_08855420(s->f7F4) > 0)
    {
        P2 p;
        p.x = 0.0f;
        p.y = s->f804[s->f7F4] * 21;
        func_088B71E4(&s->l60, 2, &p);
    }
    int ia = 0x1F40072;
    int ib = 0x1F400BA;
    if (s->f7F4 == 0)
    {
        ia = 0x1F40070;
        ib = 0x1F400B8;
    }
    else
        if (s->f7F4 == 1)
        {
            ia = 0x1F40071;
            ib = 0x1F400B9;
        }
    Layout_SetPartNamed(&s->l60, D_089B2010, ia);
    Layout_SetPartNamed(&s->l60, D_089B201C, ib);
    Layout_Update(&s->l60);
    MenuIndicator_Update(&s->l920);
    func_0889CC00(&s->bar);
}
