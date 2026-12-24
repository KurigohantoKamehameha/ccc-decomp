#include "game/battle.h"


extern "C" { int InfoRank_RollShownCount(int); void Battle_PickShownCmds(Battle *, int, int *, int); int Battle_GetInfoRank(Battle *, int, int, int); int rand(void); }
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" void Battle_RollHiddenCmds(Battle *b, int i)
{
    if (b->units[i]) {
        int n = InfoRank_RollShownCount(Battle_GetInfoRank(b, i, 3, 0));
        int ids[6];
        ids[0] = 0;
        ids[1] = 1;
        ids[2] = 2;
        ids[3] = 3;
        ids[4] = 4;
        ids[5] = 5;
        Battle_PickShownCmds(b, i, ids, n);
        Rn g;
        for (int j = 0; j < 6; j++) {
            b->side[i].used[j] = 1;
            for (int k = 0; k < n; k++)
                if (j == ids[k]) {
                    b->side[i].used[j] = 0;
                    break;
                }
            bool x = 0;
            if (b->side[i].used[j])
                x = g.Next() % 100 < 51;
            b->side[i].hiddenRolls[j] = x;
        }
    }
}
