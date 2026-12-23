#include "game/battle.h"
#include "game/battle_unit.h"
struct BattleUnitView : BattleUnit {
    bool Has() { return (f1140 & 0x10) != 0; }
};

extern "C" {
int func_08837C9C(Battle *, int);
int func_0884B8CC(int);
int func_08842870(BattleUnitView *);
int func_0884C70C(BattleUnitView *);
int func_0885204C(Battle *, int *, int, unsigned char *);
int func_0884EEBC(Battle *, int, int);
int func_08851C5C(Battle *, int *);
}
inline BattleUnitView *At(BattleUnitView **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int At2(int *c, int i) { return c[i]; }
extern "C" void func_08853C54(Battle *b)
{
    int next = b->actionIdx + 1;
    BattleUnitView *m_u;
    int c[2];
    int last = next >= 6;
    if (!(b->f32C & 2) || last)
        return;
    unsigned char hit;
    int i = 0;
    int *cmds = b->actions;
    for (; i < 2; i += 1) {
        if (func_08837C9C(b, i))
            return;
        if (At2(cmds, b->actionIdx) == 7)
            return;
        if (At2(cmds, b->actionIdx) == 8)
            return;
        if (func_0884B8CC(b->side[i].cmd[b->actionIdx]))
            return;
        m_u = At((BattleUnitView **)b->units, i);
        if (m_u->Has() && func_08842870(m_u)) {
            int o = i == 0;
            if (b->f330[o] & 0x20)
                return;
            if (!func_0884C70C(At((BattleUnitView **)b->units, o)))
                return;
            c[i] = b->side[i].cmd[next];
            c[o] = b->side[o].cmd[next];
            if (func_0884B8CC(c[i]) || func_0884B8CC(c[o])) {
                hit = 0;
                if (func_0885204C(b, c, b->actionIdx, &hit) != -1 || hit == 1)
                    return;
            }
            bool win = 0;
            if (!func_0884EEBC(b, o, next))
                win = 1;
            else {
                b->f380 = func_08851C5C(b, c);
                if (i == 0) {
                    if (b->f380 == 0)
                        win = 1;
                } else if (i == 1 && b->f380 == 1)
                    win = 1;
            }
            if (win) {
                if (i == 0)
                    b->f384 |= 1;
                else
                    b->f384 |= 2;
            } else {
                if (i == 0)
                    b->f384 |= 4;
                else
                    b->f384 |= 8;
            }
        }
    }
}
