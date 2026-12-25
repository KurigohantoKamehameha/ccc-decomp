#include "game/actor.h"
#include "game/save.h"
#include "game/chara_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/heap3_funcs.h"
#include "game/master_param_funcs.h"
#include "game/mem_funcs.h"
#include "game/servant_param_funcs.h"

inline void *operator new(unsigned int size, int tag)
{
    return Heap3_NewTagged(size, tag);
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct Param {
    char p[0x6C];

    Param() { ServantParam_Ctor((ServantParam *)this); }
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
        MasterParam_Copy(data, (int)((void *)s->charaId));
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
        ServantParam_Copy((ServantParam *)s->data, (unsigned int)((void *)s->charaId), g_Save.servantLevel);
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
        EnemyParam_Copy((EnemyParam *)s->data, (int)((void *)s->charaId), id);
    }
}

void Chara_InitParams(Actor *actor, int id, void *data, bool own)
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
