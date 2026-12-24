extern "C" {
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/chara_pack_entry.h"
#include "game/game_flags.h"
#include "game/area_shape_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/libc_funcs.h"

typedef struct Link
{
    char p[0xC];
    Actor *actor;
} Link;

extern void *Chara_GetSlot(int);

void CharaPackEntry_SetupNpc(CharaPackInfo *info)
{
    if ((Actor *)info->obj) {
        Link *l;
        ((Actor *)info->obj)->flags |= 0x800140;
        if (g_GameState.flags & GAME_DUNGEON) {
            ((Actor *)info->obj)->flags &= ~0x100;
            if (CharaId_IsNpc(((Actor *)info->obj)->id))
                ((Actor *)info->obj)->flags |= 0x10000000;
        }
        if (((Actor *)info->obj)->id == 2)
            ((Actor *)info->obj)->flags &= ~0x100;
        if (((Actor *)info->obj)->linkId != -1) {
            l = (Link *)AreaShape_FindById(((Actor *)info->obj)->linkId);
            if (l)
                l->actor = ((Actor *)info->obj);
        }
        void *slot = Chara_GetSlot(info->secondaryId);
        memcpy(info->name, slot, 0x20);
        if (info->positionDirty)
            Actor_SetPosVec((Actor *)info->obj, &info->position);
        if (info->rotationDirty)
            Actor_SetRotationVec((Actor *)info->obj, &info->rotation);
        if (strlen(info->alias))
            strcpy(((Actor *)info->obj)->name, info->alias);
        if (info->battleEnemyId != -1)
            ((Actor *)info->obj)->battleEnemyId = info->battleEnemyId;
        if (info->scriptMarker != -1)
            ((Actor *)info->obj)->scriptMarker = info->scriptMarker;
        Actor_ResetAi((Actor *)info->obj);
    }
}
}
