#include "game/funcs.h"
struct Tx { int f0; int f4; void *f8; int fC; int f10; };
void DungeonIcon_Find(struct Tx *, int, int, unsigned char);
void Chara_LoadDungeonIcon(int key, int alt, unsigned char c, unsigned char d)
{
    struct Tx t;
    DungeonIcon_Find(&t, key, alt, c);
    if (t.f8) TexBank_Load(t.f8, t.f4, d);
}
