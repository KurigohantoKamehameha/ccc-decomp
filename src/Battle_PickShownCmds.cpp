#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/libc_funcs.h"
#include "game/random_funcs.h"

struct Rng {
    unsigned long s;

    Rng() : s(rand()) {}

    unsigned short next()
    {
        s = s * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }
};

void Battle_PickShownCmds(Battle *battle, int side, int *out, int n)
{
    BattlePattern c = battle->side[side].pattern;
    bool used[6];
    used[0] = 0;
    used[1] = 0;
    used[2] = 0;
    used[3] = 0;
    used[4] = 0;
    used[5] = 0;
    bool hit[6];
    hit[0] = 0;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    hit[4] = 0;
    hit[5] = 0;
    int total = 0;
    for (int i = 0; i < 6; i++)
        out[i] = -1;
    Rng g;
    int pos = 0;
    while (n > 0) {
        int best = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i] && best < c.rates[i])
                best = c.rates[i];
        int k = 0;
        int cand[6];
        for (int i = 0; i < 6; i++) {
            if (!used[i] && best == c.rates[i]) {
                if (c.rates[i] >= g.next() % 100) {
                    cand[k++] = i;
                    hit[i] = 1;
                }
                used[i] = 1;
                total++;
            }
        }
        if (k > 0) {
            Random_ShuffleInts(cand, k);
            for (int i = 0; i < k; i++) {
                out[pos] = cand[i];
                pos++;
                if (--n <= 0)
                    break;
            }
        }
        if (total >= 6) {
            if (n <= 0)
                break;
            int m = 0;
            int rest[6];
            for (int i = 0; i < 6; i++)
                if (used[i] && !hit[i])
                    rest[m++] = i;
            if (m > 0) {
                Random_ShuffleInts(rest, m);
                for (int i = 0; i < m; i++) {
                    out[pos] = rest[i];
                    pos++;
                    if (--n <= 0)
                        break;
                }
            }
        }
    }
}
