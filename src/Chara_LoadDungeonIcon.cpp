#include "game/chara_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
struct Tx {
    int f0;
    int texBank;
    void *path;
    int fC;
    int f10;
};

void DungeonIcon_Find(struct Tx *, int, int, unsigned char);

void Chara_LoadDungeonIcon(int key, int alt, unsigned char c, unsigned char d)
{
    struct Tx t;
    DungeonIcon_Find(&t, key, alt, c);
    if (t.path)
        TexBank_Load((char *)t.path, t.texBank, d);
}
}
