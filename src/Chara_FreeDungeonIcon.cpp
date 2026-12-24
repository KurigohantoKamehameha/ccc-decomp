#include "game/funcs.h"
struct R { int a; int b; int c; int d; int e; };
extern "C" void DungeonIcon_Find(struct R *, int, int, unsigned char);
extern "C" void Chara_FreeDungeonIcon(int a, int b, unsigned char c)
{
    struct R r;
    DungeonIcon_Find(&r, a, b, c);
    if (r.c) TexBank_Free(r.b);
}
