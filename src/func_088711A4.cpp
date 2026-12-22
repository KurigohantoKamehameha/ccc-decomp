struct Chara;
struct Unit { Chara *f0; int f4; char p8[0xC]; int side; bool Is(int k) const { return side == k; } int Side() const { return side; } char p18[0x134C]; bool f1364; int f1368, f136C; };
struct S { Chara *f0; Unit *f4; char p8[0xC]; int side; char p18[0x124]; int f13C, f140, f144, f148, f14C, f150, f154;
    bool Has(int m) const { return (f140 & m) != 0; } };
struct Battle { char p[0xF4]; Unit *units[4]; Unit *At(int i) { if (i < 0 || i >= 4) return 0; return units[i]; } };
extern "C" {
Battle *Battle_Get(void);
bool func_0886C54C(int, bool);
int Chara_GetMaxHp(Chara *);
int func_08826B4C(Chara *);
int func_08827F80(Chara *);
void BattleUnit_ApplyHpMpLoss(S *, int, int);
void func_08826DDC(Chara *, int);
void func_08826D0C(Chara *, int);
void func_0886C598(S *);
}
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
extern "C" void func_088711A4(S *s, bool side)
{
    if (s->f140) {
        bool act = func_0886C54C(s->f144, side);
        int ended = 0;
        if (act) {
            int loss = 0;
            int mp = 0;
            if (s->Has(1)) {
                loss = (int)((float)(Chara_GetMaxHp(s->f0) * s->f14C) / 100.0f);
                if (func_08826B4C(s->f0) - loss <= 0)
                    loss = func_08826B4C(s->f0) - 1;
                mp = loss;
            } else if (s->Has(2)) {
                loss = (int)((float)(s->f13C * s->f14C) / 100.0f);
                if (func_08826B4C(s->f0) - loss <= 0)
                    loss = func_08826B4C(s->f0) - 1;
            } else if (s->Has(4) || s->Has(0x20)) {
                loss = -1;
                Battle *b = Battle_Get();
                if (b) {
                    Unit *u = At(b->units, s->f154);
                    loss = func_08827F80(u->f0);
                }
                int v = loss == -1 ? s->f14C : (int)((float)(loss * s->f14C) * 0.0625f);
                loss = v;
                if (s->Has(4) && s->f150 > 0)
                    loss = v * s->f150;
                if (func_08826B4C(s->f0) - loss <= 0)
                    loss = func_08826B4C(s->f0) - 1;
            }
            if (s->f144 != 3) {
                if (--s->f148 < 0)
                    ended = true;
            }
            if (loss > 0) {
                BattleUnit_ApplyHpMpLoss(s, loss, 0);
                int show = 1;
                if (side && s->side != 0 && s->side != 2)
                    show = 0;
                if (show) {
                    s->f4->f1364 = true;
                    s->f4->f1368 += loss;
                }
            }
            if (mp > 0) {
                func_08826DDC(s->f4->f0, mp);
                int show = 1;
                if (side && s->f4->Side() && s->f4->Side() != 2)
                    show = 0;
                if (show) {
                    s->f4->f1364 = true;
                    s->f4->f136C += mp;
                }
            }
            if (func_08826B4C(s->f0) <= 0)
                func_08826D0C(s->f0, 1);
        }
        if (ended)
            func_0886C598(s);
    }
}
