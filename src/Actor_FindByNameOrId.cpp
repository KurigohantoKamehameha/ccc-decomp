#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];

Actor *Actor_FindByNameOrId(const char *name)
{
    int id = Chara_FindIdByName(name);
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (strcmp(actor->name, name) == 0 || id == actor->id)
                return actor;
        }
    }
    return 0;
}
}
