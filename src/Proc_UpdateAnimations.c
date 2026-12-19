#include "game/actor_flag_groups.h"
#include "game/save.h"
#include "game/funcs.h"

typedef struct {
    FlagActor base;
    char pad4C[0x18];
    int paused;
} AnimatedActor;

extern int CharaRes_AllReady(void);
extern unsigned char func_08805724(void);
extern void func_0881A984(void *);

void Proc_UpdateAnimations(void)
{
    if (!CharaRes_AllReady()) return;
    int i;
    for (i = 0; i < 4; ++i) {
        ActorNode *head = &g_ActorMgr.groups[i].head;
        ActorNode *node;
        for (node = head->next; node != head; node = node->next) {
            FlagActor *actor = node->actor;
            if (actor->flags[1] & 0x4000) continue;
            if (((AnimatedActor *)actor)->paused) continue;
            if (!(g_GameState.flags & 0x40)) {
                if (!(actor->status & 0x1000) && (actor->status & 4) && !func_08805724()) continue;
            } else {
                if (!(actor->status & 0x1000) && (actor->status & 4)) continue;
            }
            if (actor->status & 8) continue;
            Actor_UpdateScript(actor);
            func_0881A984(actor);
            if (actor->status & 0x100000) {
                Actor_UpdateScript(actor);
                actor->status &= ~0x100000u;
            }
        }
    }
}
