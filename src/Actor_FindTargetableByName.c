#include "game/actor.h"

extern Actor g_ActorMgr[4];
extern int strcmp(const char *, const char *);
extern int Chara_FindIdByName(const char *);
extern int Actor_IsTargetable(Actor *, void *);
Actor *Actor_FindTargetableByName(const char *name)
{
    int id = Chara_FindIdByName(name);
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if ((strcmp(actor->name, name) == 0 || id == actor->id) && Actor_IsTargetable(actor, 0))
                return actor;
        }
    }
    return 0;
}
