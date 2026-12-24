#include "game/dungeon_select_funcs.h"

struct Msg {
    int a;
    int b;
    unsigned char c;
};

inline bool operator==(const Msg &x, const Msg &y)
{
    return x.a == y.a && x.b == y.b && x.c == y.c;
}

struct S {
    char pad[0x14];
    Msg m;
};

inline bool operator!=(const Msg &x, const Msg &y)
{
    return !(x == y);
}

void DungeonSelect_SetParam(void *s, const void *m)
{
    if (*((const Msg *)m) != ((S *)s)->m)
        ((S *)s)->m = *((const Msg *)m);
}
