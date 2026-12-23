#include "game/battle.h"
#include "game/battle_hud.h"

struct Pd { char _0[0x3C]; int f3C; char _1[0x14]; int f54; };
struct Snd; struct Ie { int v; }; struct Ix2 { char p[0x104]; union { int f104[7]; Ie w[7]; struct { int v[7]; } a; }; }; struct Iv { int v[256]; }; struct Iw { int v[2]; };
struct BattleHudView : BattleHud { void Clr(int i) { f8C0[i].on = 0; f8C0[i].time = 0; }     bool On() const { return f7EC & 1; } };
extern "C" { extern Pd g_Pad; extern Snd *g_Sound; int func_08856E04(BattleHudView *); int func_0884C310(void); void func_08857E9C(BattleHudView *); int func_08857F2C(BattleHudView *); void func_0884DF74(Battle *); void Sound_PlaySeIndex(Snd *, int, bool, void *, int, int);
void func_08856B94(BattleHudView *, int, int, int, int); void func_08837088(Battle *, int *, int *, int); int Battle_TryChangeCmd(Battle *, int, int *, int); int Pad_IsFastRepeat(Pd *, int); int func_0884B8E0(int); int Battle_GetCmdMpCost(Battle *, int, int); }
inline bool P3C(const Pd &p) { return p.f3C == 0; }
inline bool P54(const Pd &p) { return p.f54 == 0; }
inline void Se(int n, bool c = true) { Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40); }
inline void Ad(int &a, int v) { a += v; }
inline int Low(int v) { int r = 0; bool n = v < 0; if (!n) r = v; return r; }
extern "C" int Battle_UpdateCmdSelect(Battle *s)
{
    int res = 0;
    if (!((BattleHudView *)s->hud))
        return res;
    if (func_08856E04((BattleHudView *)s->hud))
        return 1;
    if (((BattleHudView *)s->hud)->f740 == 3)
        return res;
    switch (s->f428) {
    case 0:
        if (P3C(g_Pad)) {
            if (s->actionIdx >= 6)
                Se(7);
            else if (func_0884C310() == 1 && !((BattleHudView *)s->hud)->On()) {
                func_08857E9C((BattleHudView *)s->hud);
                s->f428++;
                return res;
            } else if (!func_0884C310() && !((BattleHudView *)s->hud)->On())
                Se(7);
        }
        break;
    case 1:
        int r = func_08857F2C((BattleHudView *)s->hud);
        if (r > 0) {
            s->fF0 |= 4;
            func_0884DF74(s);
            return 1;
        }
        if (r < 0)
            s->f428 = 0;
        return res;
    }
    int *c = &s->actionIdx;
    bool ok = false;
    bool top = false;
    int v = 0;
    if (*c >= 6) {
        if (P54(g_Pad) && !((BattleHudView *)s->hud)->On()) {
            func_08856B94(((BattleHudView *)s->hud), 3, 1, 0, 1);
            for (int i = 0; i < 6; i++)
                func_08837088(s, ((int *)&s->side), &s->side[1].cmd[0], i);
            Se(4);
        } else
            ok = 1;
    } else {
        int d = 0;
        if (!((BattleHudView *)s->hud)->On())
            d = Battle_TryChangeCmd(s, v, ((int *)&s->side), *c);
        if (d)
            *c += d;
        else
            ok = 1;
        if (*c >= 6) {
            top = 1;
            func_08856B94(((BattleHudView *)s->hud), 2, 1, 0, 1);
        }
    }
    if (ok && Pad_IsFastRepeat(&g_Pad, 0xA) && !((BattleHudView *)s->hud)->On()) {
        if (*c < 6) {
            if (*c == 0 && ((Iv *)&((Iv *)s)->v[*c])->v[0x41] == 0) {
                if (s->side[0].supportAction == *c && ((Iv *)s)->v[0x7F] != -1)
                    Se(5);
            } else
                Se(5);
            if (func_0884B8E0(s->side[0].cmd[*c])) {
                if (s->side[0].fB8 > 0)
                    s->side[0].fB8--;
            }
            v = Battle_GetCmdMpCost(s, v, *c);
            Battle *b = Battle_Get();
            if (b)
                Ad(b->side[0].f50, -v);
            s->side[0].cmd[*c] = 0;
            if (s->side[0].supportAction == *c)
                ((Iv *)s)->v[0x7F] = -1;
            ((BattleHudView *)s->hud)->Clr(*c);
        }
        *c = *c - 1;
        *c = Low(*c);
        if (*c == 5) {
            func_08856B94(((BattleHudView *)s->hud), 2, 1, 1, 1);
            Se(5);
        }
    }
    if (*c >= 6 && top) {
        *c = 6;
        s->side[0].f48 = 0;
    }
    return res;
}
