#include "game/random_funcs.h"

extern "C" {
extern unsigned int D_08AEFEE4[624];
extern int D_08AF08A4;
extern unsigned int D_08A2A3A0;

void Random_Seed(int seed)
{
    unsigned int s = seed;
    if (!s)
        s = D_08A2A3A0 + 0x1571;
    D_08A2A3A0 = s;
    D_08AEFEE4[0] = s;
    for (D_08AF08A4 = 1; D_08AF08A4 < 624; D_08AF08A4++)
        D_08AEFEE4[D_08AF08A4] =
            1812433253 * (D_08AEFEE4[D_08AF08A4 - 1] ^ (D_08AEFEE4[D_08AF08A4 - 1] >> 30)) + D_08AF08A4;
}
}
