extern "C" {
#include "game/save.h"
#include "game/actor.h"
typedef struct { char p[0xC]; Actor *actor; } Link;
typedef struct { int f0; Actor *obj; char f8[0x20]; char name[0x28]; char pos[0x10], rot[0x10]; char p70[0xC]; int f7C; char p80[0x1C]; int f9C, fA0; char pA4[8]; unsigned char fAC, fAD; } E;
extern int CharaId_IsNpc(int);
extern Link *AreaShape_FindById(int);
extern void *Chara_GetSlot(int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern void Actor_SetPosVec(Actor *, void *);
extern void Actor_SetRotationVec(Actor *, void *);
extern void Actor_ResetAi(Actor *);
void CharaPackEntry_SetupNpc(E *e)
{
    if (e->obj) {
        Link *l;
        e->obj->flags |= 0x800140;
        if (g_GameState.flags & 0x40) {
            e->obj->flags &= ~0x100;
            if (CharaId_IsNpc(e->obj->id))
                e->obj->flags |= 0x10000000;
        }
        if (e->obj->id == 2)
            e->obj->flags &= ~0x100;
        if (e->obj->linkId != -1) {
            l = AreaShape_FindById(e->obj->linkId);
            if (l)
                l->actor = e->obj;
        }
        void *slot = Chara_GetSlot(e->f7C);
        memcpy(e->f8, slot, 0x20);
        if (e->fAC)
            Actor_SetPosVec(e->obj, e->pos);
        if (e->fAD)
            Actor_SetRotationVec(e->obj, e->rot);
        if (strlen(e->name))
            strcpy(e->obj->name, e->name);
        if (e->f9C != -1)
            e->obj->battleEnemyId = e->f9C;
        if (e->fA0 != -1)
            e->obj->f1BC8 = e->fA0;
        Actor_ResetAi(e->obj);
    }
}
}
