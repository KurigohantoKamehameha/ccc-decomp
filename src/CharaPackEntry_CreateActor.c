#include "game/chara_pack_entry.h"

extern void *Chara_LoadModel(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int);
extern void CharaPackEntry_SetupMaster(CharaPackInfo *);
extern void CharaPackEntry_SetupServant(CharaPackInfo *);
extern void CharaPackEntry_SetupNpc(CharaPackInfo *);
void CharaPackEntry_CreateActor(CharaPackInfo *e)
{
    e->obj = Chara_LoadModel(e->side, e->id, e->secondaryId, e->linkId, e->f84, e->player, e->fA4, e->f90, e->f98, e->costume, e->variant, e->quiet, e->force, e->altData, e->async);
    switch (e->role) {
    case 0:
    case 2:
        if (e->obj)
            CharaPackEntry_SetupMaster(e);
        break;
    case 1:
    case 3:
        if (e->obj)
            CharaPackEntry_SetupServant(e);
        break;
    case 4:
        if (e->obj)
            CharaPackEntry_SetupNpc(e);
        break;
    }
    e->ready = 1;
    e->state = 3;
}
