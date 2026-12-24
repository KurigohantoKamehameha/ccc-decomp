#include "game/osioki.h"

extern "C" {
extern const char s_pack_osioki[1], Osioki_LoadAssets_method[1];
extern void Pak_Request(const char *, int, int, void *, void *);
extern int Pak_PendingCount(void);
extern const char *Osioki_MakePakPath(Osioki *, int, unsigned char);
extern void Osioki_SetPhase(void *, int);
extern void Osioki_SetState(void *, const char *, void *);

void Osioki_LoadPack(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        Pak_Request(s_pack_osioki, 0, -1, 0, 0);
        Pak_Request(Osioki_MakePakPath(osioki, osioki->charaId, 0), 0, -1, 0, 0);
        Osioki_SetPhase(((char *)&osioki->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Osioki_SetState(((char *)&osioki->state), Osioki_LoadAssets_method, 0);
        break;
    }
}
}
