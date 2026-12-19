typedef struct FlagActor {
    char pad00[0x40];
    unsigned int flags;
    char pad44[0x930 - 0x44];
    struct FlagActor *fallback;
    struct FlagActor *partner;
} FlagActor;

typedef struct ActorNode {
    FlagActor *actor;
    struct ActorNode *next;
} ActorNode;

typedef struct {
    ActorNode head;
    char pad08[0x1C10 - 8];
} ActorGroup;

extern struct {
    char pad00[0x910];
    ActorGroup groups[4];
} g_ActorMgr;

void func_08821904(FlagActor *selected, int mode, int enabled)
{
    FlagActor *other = 0;
    int i;
    if (mode == 1 && selected) {
        if (selected->partner) other = selected->partner;
        else if (selected->fallback) other = selected->fallback;
    }
    for (i = 0; i < 4; ++i) {
        ActorNode *head = &g_ActorMgr.groups[i].head;
        ActorNode *node;
        for (node = head->next; node != head; node = node->next) {
            FlagActor *actor = node->actor;
            if (enabled) {
                if (actor != selected && actor != other)
                    actor->flags |= 0x4000;
            } else {
                actor->flags &= ~0x4000u;
            }
        }
    }
}
