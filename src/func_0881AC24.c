#include "game/actor_action.h"
#include "game/save.h"

typedef struct {
    char pad00[0x2C];
    unsigned flags;
} ActionInfo;

extern unsigned char func_08805724(void);
extern unsigned func_08966F90(void);
extern ActionInfo *func_0895BAD4(int);
extern int func_0881B128(ActionActor *, void *);

int func_0881AC24(ActionActor *actor)
{
    int action = -1;
    if (!(actor->pending & 1) || func_08805724() ||
        (actor->status & 0x8000400) || !(g_GameState.flags & 0x40) ||
        (actor->status & 0x202)) return -1;

    if (!(actor->options & 0x40)) {
        if (!actor->kind) {
            if (!(func_08966F90() & 0x1C0)) return -1;
            ActionInfo *info = func_0895BAD4(0);
            if (info && (info->flags & 2)) return -1;
        }
        if ((actor->options & 0x20) || (actor->pending & 4))
            action = func_0881B128(actor, actor->alternate);
        else
            action = func_0881B128(actor, actor->normal);
    }
    if (action != -1) actor->pending |= 2;
    return action;
}
