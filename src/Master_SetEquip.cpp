#include "game/actor.h"

extern "C" {
typedef struct Param
{
    char pad[0xA];
    short a, b, c, d;
} Param;

extern int Chara_GetKind(Actor *), Chara_GetMaxMp(Actor *), Chara_GetMp(Actor *);
extern void Chara_RecalcMaxMp(Actor *, unsigned char), Chara_SetMp(Actor *, int);

void Master_SetEquip(Actor *actor, int slot, int a, int b, unsigned char keep)
{
    if (actor->data && !Chara_GetKind(actor)) {
        Param *p = (Param *)actor->data;
        if (!slot) {
            p->a = a;
            p->b = b;
        } else if (slot == 1) {
            p->c = a;
            p->d = b;
        }
        Chara_RecalcMaxMp(actor, keep);
        if (keep) {
            int max = Chara_GetMaxMp(actor);
            if (max < Chara_GetMp(actor))
                Chara_SetMp(actor, Chara_GetMaxMp(actor));
        } else
            Chara_SetMp(actor, Chara_GetMaxMp(actor));
    }
}
}
