#include "game/actor.h"
#include "game/save.h"

extern "C" {
int Chara_GetKind(Actor *);
void *Heap3_NewTagged(unsigned int, int);
void *Mem_New(unsigned int);
void Mem_Free(void *);
void ServantParam_Ctor(void *);
void MasterParam_Copy(void *, void *);
void ServantParam_Copy(void *, void *, int);
void EnemyParam_Copy(void *, void *, int);
}

inline void *operator new(unsigned int n, int h)
{
    return Heap3_NewTagged(n, h);
}

inline void *operator new(unsigned int n)
{
    return Mem_New(n);
}

struct Param {
    char p[0x6C];

    Param() { ServantParam_Ctor(this); }
};

inline void Set0(Actor *s, int id, void *data, int own)
{
    if (data && !own)
        s->data = data;
    else {
        if (!own || !data) {
            if (s->async)
                s->data = Heap3_NewTagged(0x16, 1);
            else
                s->data = Mem_New(0x16);
            s->flags |= ACTOR_OWNS_DATA;
            data = s->data;
        } else
            s->data = data;
        MasterParam_Copy(data, (void *)s->charaId);
    }
}

inline void Set1(Actor *s, int id, void *data, int own)
{
    if (data && !own)
        s->data = data;
    else {
        if (!own || !data) {
            if (s->async)
                s->data = new (1) Param;
            else
                s->data = new Param;
            s->flags |= ACTOR_OWNS_DATA;
        } else
            s->data = data;
        ServantParam_Copy(s->data, (void *)s->charaId, g_Save.servantLevel);
    }
}

inline void Set2(Actor *s, int id, void *data, int own)
{
    if (data && !own)
        s->data = data;
    else {
        if (!own || !data) {
            if (s->data) {
                Mem_Free(s->data);
                s->data = 0;
            }
            if (s->async)
                s->data = Heap3_NewTagged(0x58, 1);
            else
                s->data = Mem_New(0x58);
            s->flags |= ACTOR_OWNS_DATA;
        } else
            s->data = data;
        EnemyParam_Copy(s->data, (void *)s->charaId, id);
    }
}

extern "C" void Chara_InitParams(Actor *actor, int id, void *data, bool own)
{
    switch (Chara_GetKind(actor)) {
    case 0:
        Set0(actor, id, data, own);
        break;
    case 1:
        Set1(actor, id, data, own);
        break;
    case 2:
        Set2(actor, id, data, own);
        break;
    default:
        actor->data = 0;
        break;
    }
}
