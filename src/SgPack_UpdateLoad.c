#include "game/sg_pack.h"

extern int Pak_Request(SgPack *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgPack_Release(void);
void SgPack_UpdateLoad(SgPack *s)
{
    switch (s->state) {
    case 4:
        break;
    case 1:
        if (!Pak_Request(s, 0, -1, 0, 0)) {
            s->state = 0;
            SgPack_Release();
        } else
            s->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->state++;
        break;
    case 3:
        if (TexBank_Load(s->texturePath, s->imageId >> 16, 0))
            s->state++;
        break;
    }
}
