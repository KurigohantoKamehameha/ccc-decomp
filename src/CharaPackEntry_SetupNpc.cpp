extern "C" {
#include "game/save.h"
#include "game/actor.h"
#include "game/chara_pack_entry.h"
typedef struct { char p[0xC]; Actor *actor; } Link;

extern int CharaId_IsNpc(int);
extern Link *AreaShape_FindById(int);
extern void *Chara_GetSlot(int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern void Actor_SetPosVec(Actor *, void *);
extern void Actor_SetRotationVec(Actor *, void *);
extern void Actor_ResetAi(Actor *);
void CharaPackEntry_SetupNpc(CharaPackInfo *info)
{
    if (((Actor *)info->obj)) {
        Link *l;
        ((Actor *)info->obj)->flags |= 0x800140;
        if (g_GameState.flags & 0x40) {
            ((Actor *)info->obj)->flags &= ~0x100;
            if (CharaId_IsNpc(((Actor *)info->obj)->id))
                ((Actor *)info->obj)->flags |= 0x10000000;
        }
        if (((Actor *)info->obj)->id == 2)
            ((Actor *)info->obj)->flags &= ~0x100;
        if (((Actor *)info->obj)->linkId != -1) {
            l = AreaShape_FindById(((Actor *)info->obj)->linkId);
            if (l)
                l->actor = ((Actor *)info->obj);
        }
        void *slot = Chara_GetSlot(info->secondaryId);
        memcpy(info->name, slot, 0x20);
        if (info->positionDirty)
            Actor_SetPosVec(((Actor *)info->obj), ((char *)&info->position));
        if (info->rotationDirty)
            Actor_SetRotationVec(((Actor *)info->obj), ((char *)&info->rotation));
        if (strlen(info->alias))
            strcpy(((Actor *)info->obj)->name, info->alias);
        if (info->battleEnemyId != -1)
            ((Actor *)info->obj)->battleEnemyId = info->battleEnemyId;
        if (info->scriptMarker != -1)
            ((Actor *)info->obj)->scriptMarker = info->scriptMarker;
        Actor_ResetAi(((Actor *)info->obj));
    }
}
}
