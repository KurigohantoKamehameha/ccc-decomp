#include "game/osioki_funcs.h"

extern "C" {
typedef struct B B;

struct B {
    char pad[0x318];
    unsigned char b;
};

extern int Osioki_GetModeDone(void *sArg)
{
    B *s = (B *)sArg;
    struct B *new_var2;
    volatile unsigned char new_var;
    new_var2 = &(*s);
    new_var = (*new_var2).b;
    return new_var;
}
}
