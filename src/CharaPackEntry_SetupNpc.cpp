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
void CharaPackEntry_SetupNpc(CharaPackInfo *e)
{
    if (((Actor *)e->obj)) {
        Link *l;
        ((Actor *)e->obj)->flags |= 0x800140;
        if (g_GameState.flags & 0x40) {
            ((Actor *)e->obj)->flags &= ~0x100;
            if (CharaId_IsNpc(((Actor *)e->obj)->id))
                ((Actor *)e->obj)->flags |= 0x10000000;
        }
        if (((Actor *)e->obj)->id == 2)
            ((Actor *)e->obj)->flags &= ~0x100;
        if (((Actor *)e->obj)->linkId != -1) {
            l = AreaShape_FindById(((Actor *)e->obj)->linkId);
            if (l)
                l->actor = ((Actor *)e->obj);
        }
        void *slot = Chara_GetSlot(e->secondaryId);
        memcpy(e->name, slot, 0x20);
        if (e->positionDirty)
            Actor_SetPosVec(((Actor *)e->obj), ((char *)&e->position));
        if (e->rotationDirty)
            Actor_SetRotationVec(((Actor *)e->obj), ((char *)&e->rotation));
        if (strlen(e->alias))
            strcpy(((Actor *)e->obj)->name, e->alias);
        if (e->battleEnemyId != -1)
            ((Actor *)e->obj)->battleEnemyId = e->battleEnemyId;
        if (e->fA0 != -1)
            ((Actor *)e->obj)->f1BC8 = e->fA0;
        Actor_ResetAi(((Actor *)e->obj));
    }
}
}
