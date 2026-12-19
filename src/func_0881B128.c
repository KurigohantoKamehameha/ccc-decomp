#include "game/actor_action.h"

typedef struct {
    char pad00[0xD8];
    int firstLock, secondLock;
    char padE0[0x160];
    unsigned inputs[5];
} RuleActor;

typedef struct {
    int field;
    unsigned baseMask, mask, required;
    int action, checkFirst, checkSecond, useCost;
} ActionRule;

extern int func_0896B8E4(void);
extern int func_0881AB30(ActionActor *, int *);
extern void func_088272C4(ActionActor *, int);

#define RULE(ptr) ((ActionRule *)(ptr))
#define STATE(ptr) ((RuleActor *)(ptr))

int func_0881B128(ActionActor *actor, void *rules)
{
    int result = -1;
    int cost = 0;
    if (!actor->kind) {
        ActionActor *partner = actor->partner;
        if (partner && ((partner->pending & 0x4000) || (partner->status & 0x20))) return -1;
        if (!func_0896B8E4()) return -1;
    }
    for (; RULE(rules)->field != -1; rules = (ActionRule *)rules + 1) {
        unsigned input;
        switch (RULE(rules)->field) {
        case 0: input = STATE(actor)->inputs[0]; break;
        case 1: input = STATE(actor)->inputs[1]; break;
        case 2: input = STATE(actor)->inputs[2]; break;
        case 3: input = STATE(actor)->inputs[3]; break;
        case 4: input = STATE(actor)->inputs[4]; break;
        default: input = 0; break;
        }
        if (!(STATE(actor)->inputs[0] & RULE(rules)->baseMask) && RULE(rules)->baseMask) continue;
        if (!(input & RULE(rules)->mask)) continue;
        if ((actor->options & RULE(rules)->required) != RULE(rules)->required) continue;
        if (RULE(rules)->checkFirst && STATE(actor)->firstLock) continue;
        if (RULE(rules)->checkSecond && STATE(actor)->secondLock) continue;
        if (RULE(rules)->useCost && !func_0881AB30(actor, &cost)) continue;
        if (RULE(rules)->useCost) func_088272C4(actor, (int)-(float)cost);
        result = RULE(rules)->action;
    }
    return result;
}
