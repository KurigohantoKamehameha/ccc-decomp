#include "game/sg_pack.h"

extern "C" {
extern int Pak_Request(SgPack *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgPack_Release(void);

void SgPack_UpdateLoad(SgPack *pack)
{
    switch (pack->state) {
    case 4:
        break;
    case 1:
        if (!Pak_Request(pack, 0, -1, 0, 0)) {
            pack->state = 0;
            SgPack_Release();
        } else
            pack->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            pack->state++;
        break;
    case 3:
        if (TexBank_Load(pack->texturePath, pack->imageId >> 16, 0))
            pack->state++;
        break;
    }
}
}
