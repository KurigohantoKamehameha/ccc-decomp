#include "game/unsized.h"
extern char D_08A2C008[UNSIZED];
char *strrev(char *s);
char *itoa(int n, char *s, int base)
{
    int neg = n < 0;
    unsigned int u;
    int i;
    if (neg && base == 10)
        u = -n;
    else
        u = n;
    i = 0;
    do {
        s[i++] = D_08A2C008[u % base];
    } while ((u /= base) != 0);
    if (neg)
        s[i++] = '-';
    s[i] = 0;
    return strrev(s);
}
