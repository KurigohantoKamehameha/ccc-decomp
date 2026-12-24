#include "game/actor.h"

typedef struct {
    int field;
    unsigned baseMask, mask, required;
    int action, checkFirst, checkSecond, useCost;
} ActionRule;

extern int Area_AllowsAiRules(void);
extern int Actor_CanPaySkillCost(Actor *, int *);
extern void Chara_AddMp(Actor *, int);

#define RULE(ptr) ((ActionRule *)(ptr))

int Actor_MatchRules(Actor *actor, void *rules)
{
    int result = -1;
    int cost = 0;
    if (!actor->kind) {
        Actor *partner = actor->partner;
        if (partner && ((partner->stateFlags & 0x4000) || (partner->flags & 0x20))) return -1;
        if (!Area_AllowsAiRules()) return -1;
    }
    for (; RULE(rules)->field != -1; rules = (ActionRule *)rules + 1) {
        unsigned input;
        switch (RULE(rules)->field) {
        case 0: input = actor->buttons[0]; break;
        case 1: input = actor->buttons[1]; break;
        case 2: input = actor->buttons[2]; break;
        case 3: input = actor->buttons[3]; break;
        case 4: input = actor->buttons[4]; break;
        default: input = 0; break;
        }
        if (!(actor->buttons[0] & RULE(rules)->baseMask) && RULE(rules)->baseMask) continue;
        if (!(input & RULE(rules)->mask)) continue;
        if ((actor->options & RULE(rules)->required) != RULE(rules)->required) continue;
        if (RULE(rules)->checkFirst && actor->firstLock) continue;
        if (RULE(rules)->checkSecond && actor->secondLock) continue;
        if (RULE(rules)->useCost && !Actor_CanPaySkillCost(actor, &cost)) continue;
        if (RULE(rules)->useCost) Chara_AddMp(actor, (int)-(float)cost);
        result = RULE(rules)->action;
    }
    return result;
}
