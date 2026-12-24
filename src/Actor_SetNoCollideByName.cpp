#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"

extern "C" {
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);

void Actor_SetNoCollideByName(const char *name, int enabled)
{
    ActorLink *node = 0;
    Actor *actor = 0;
    int i = 0;
    do {
        ActorLink *head = &g_ActorMgr[i].node;
        node = head->next;
        while (node != head) {
            actor = node->actor;
            if (actor && strlen(actor->name) && !strcmp(actor->name, name)) {
                if (enabled)
                    actor->stateFlags |= ACTOR_STATE_DISABLED;
                else
                    actor->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
            node = node->next;
        }
        ++i;
    } while (i <= 3);
}
}
