#include "game/random_funcs.h"

extern "C" {
extern unsigned int D_08AEFEE4[624];
extern int D_08AF08A4;
extern unsigned int D_08A2A3A4[2];

unsigned int Random_Next(void)
{
    unsigned int y;
    if (D_08AF08A4 >= 624) {
        int k;
        if (D_08AF08A4 == 625)
            Random_Seed(0);
        for (k = 0; k < 227; k++) {
            y = (D_08AEFEE4[k] & 0x80000000) | (D_08AEFEE4[k + 1] & 0x7FFFFFFF);
            D_08AEFEE4[k] = D_08AEFEE4[k + 397] ^ (y >> 1) ^ D_08A2A3A4[y & 1];
        }
        for (; k < 623; k++) {
            y = (D_08AEFEE4[k] & 0x80000000) | (D_08AEFEE4[k + 1] & 0x7FFFFFFF);
            D_08AEFEE4[k] = D_08AEFEE4[k - 227] ^ (y >> 1) ^ D_08A2A3A4[y & 1];
        }
        y = (D_08AEFEE4[623] & 0x80000000) | (D_08AEFEE4[0] & 0x7FFFFFFF);
        D_08AEFEE4[623] = D_08AEFEE4[396] ^ (y >> 1) ^ D_08A2A3A4[y & 1];
        D_08AF08A4 = 0;
    }
    y = D_08AEFEE4[D_08AF08A4];
    D_08AF08A4 = D_08AF08A4 + 1;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= y >> 18;
    return y;
}
}
