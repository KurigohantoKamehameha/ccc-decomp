extern "C" {
#include "game/save.h"
typedef struct { char p[0x14]; int kind; int f18; unsigned int flags; int f20; int id; char q[0x968]; char name[0x1234]; int f1BC4, f1BC8; } Actor;
typedef struct { char p[0xC]; Actor *actor; } Link;
typedef struct { int f0; Actor *obj; char f8[0x20]; char name[0x28]; char pos[0x10], rot[0x10]; char p70[0xC]; int f7C; char p80[0x1C]; int f9C, fA0; char pA4[8]; unsigned char fAC, fAD; } E;
extern int func_08821DD8(int);
extern Link *func_088DB2E4(int);
extern void *Chara_GetSlot(int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern void Actor_SetPosVec(Actor *, void *);
extern void Actor_SetRotationVec(Actor *, void *);
extern void func_0882A074(Actor *);
void func_088145B8(E *e)
{
    if (e->obj) {
        Link *l;
        e->obj->flags |= 0x800140;
        if (g_GameState.flags & 0x40) {
            e->obj->flags &= ~0x100;
            if (func_08821DD8(e->obj->kind))
                e->obj->flags |= 0x10000000;
        }
        if (e->obj->kind == 2)
            e->obj->flags &= ~0x100;
        if (e->obj->id != -1) {
            l = func_088DB2E4(e->obj->id);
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
            e->obj->f1BC4 = e->f9C;
        if (e->fA0 != -1)
            e->obj->f1BC8 = e->fA0;
        func_0882A074(e->obj);
    }
}
}
