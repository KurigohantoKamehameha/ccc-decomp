#include "game/actor_flag_groups.h"

typedef struct {
    FlagActor base;
    char gap[0x990 - sizeof(FlagActor)];
    char name[];
} NamedActor;

extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);

void func_08817FD4(const char *name, int enabled)
{
    ActorNode *node = 0;
    NamedActor *actor = 0;
    int i = 0;
    do {
        ActorNode *head = &g_ActorMgr.groups[i].head;
        node = head->next;
        while (node != head) {
            actor = (NamedActor *)node->actor;
            if (actor && strlen(actor->name) && !strcmp(actor->name, name)) {
                if (enabled)
                    actor->base.flags[1] |= 0x4000;
                else
                    actor->base.flags[1] &= ~0x4000;
            }
            node = node->next;
        }
        ++i;
    } while (i <= 3);
}
