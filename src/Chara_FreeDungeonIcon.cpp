#include "game/chara_funcs.h"
#include "game/tex_bank_funcs.h"

struct R {
    int a;
    int b;
    int c;
    int d;
    int e;
};

extern "C" void DungeonIcon_Find(struct R *, int, int, unsigned char);

void Chara_FreeDungeonIcon(int key, int alt, unsigned char c)
{
    struct R r;
    DungeonIcon_Find(&r, key, alt, c);
    if (r.c)
        TexBank_Free(r.b);
}
