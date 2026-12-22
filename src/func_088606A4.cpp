struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union Color { struct { unsigned char r, g, b, a; }; int v; };
extern "C" int func_08854B0C(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
struct __attribute__((aligned(16))) V { float x, y, z; };
struct Actor; struct Hand { Actor *a; };
struct Side { int f0, f4; Hand *f8; };
struct Battle { char p[0xF4]; Side fF4; };
struct S { char p[0x60]; char l60[0x794]; int f7F4; int f7F8[3]; int f804[3]; int Top() const { return f7F8[f7F4] - f804[f7F4]; } int Sk(int i) const { return f7F8[f7F4] - f804[f7F4] + i; } int Row() const { return f804[f7F4]; } };
union Flags { int v; struct { int k; } b; };
extern "C" {
Battle *Battle_Get(void);
void func_088554BC(void *, int, V *, Color *);
extern const char D_089B1DB8[1], D_089B1728[1], D_089B1714[1], D_089B171C[1], D_089B2034[1], D_089B203C[1], D_089B2028[1];
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, P2 *);
Color Layout_GetPartColorNamed(void *, const char *);
int func_088286D4(Actor *, int, int);
int func_08825358(int, void *, unsigned char);
int func_08806C18(int);
void BattleHud_DrawSkillRow(int, int, int, int, int, int, int, unsigned int, int, Actor *, unsigned char, int);
extern unsigned char D_08A2868C;
extern Flags D_08A28690;
int func_088270A0(Actor *);
int Chara_GetHp(Actor *);
void func_08854F78(int, int, int, Color, int, int, int);
void BattleHud_DrawPercentBar(int, int, unsigned int, int, int, int, int, unsigned int, float, float);
}
extern "C" void func_088606A4(S *s)
{
    Battle *b = Battle_Get();
    if (!b)
        return;
    Side *sd = &b->fF4;
    Hand *h = sd->f8;
    if (!h)
        return;
    V v;
    Color c;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    func_088554BC(s->l60, 4, &v, &c);
    P2 icon(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B1DB8), &icon);
    P2 cost(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B1728), &cost);
    P2 ic(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B1714), &ic);
    P2 name(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B171C), &name);
    int top = s->f7F4[s->f7F8] - s->f7F4[s->f804];
    int none = 1;
    for (int i = 0; i < 6; i++) {
        unsigned int col = (c.a << 24) | 0xF0F0F0;
        int idx = top;
        idx += i;
        int sk = func_088286D4(h->a, (int)((unsigned int)top + i), 0);
        if (sk != -1) {
            if (s->f7F4[s->f804] == i)
                col = (c.a << 24) | 0x48300D;
            if (!func_08825358(sk, h->a, 0))
                col = (c.a << 24) | 0x969696;
            if (func_08806C18(sk))
                col = (c.a << 24) | 0x969696;
            func_08854B0C(icon.x, icon.y + (float)(i * 21), 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1090020, 0, 15, true, true);
            BattleHud_DrawSkillRow((int)ic.x, (int)ic.y, (int)name.x, (int)name.y, (int)cost.x, (int)cost.y, sk, col, i, h->a, s->f7F4[s->f804] == i, c.v);
            none = 0;
        }
    }
    if (none) {
        D_08A2868C = 1;
        D_08A28690.v = 0;
        D_08A28690.b.k = 16;
    }
    func_088554BC(s->l60, 0, &v, &c);
    Actor *a = h->a;
    int max = func_088270A0(a);
    int hp = Chara_GetHp(a);
    int pct = 0;
    if (hp > 0)
        pct = (int)((float)max / (float)hp * 100.0f);
    P2 q(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B2034), &q);
    func_08854B0C(q.x, q.y, 1.0f, 1.0f, 0.0f, (c.a << 24) | 0xFFFFFF, 0, 0, 0x1F40074, 0, 14, true, true);
    P2 num(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B203C), &num);
    c = Layout_GetPartColorNamed(s->l60, D_089B203C);
    func_08854F78(max, (int)num.x, (int)num.y, c, 14, 0x1340016, 12);
    P2 bar(0.0f, 0.0f);
    Layout_GetPartPos(s->l60, Layout_FindPart(s->l60, D_089B2028), &bar);
    int bx = (int)bar.x, by = (int)bar.y;
    float fp = (float)pct;
    BattleHud_DrawPercentBar(bx, by, (c.a << 24) | 0xFFFFFF, 0x1F40028, 0, 0, 14, 0, fp, 0.0f);
}
