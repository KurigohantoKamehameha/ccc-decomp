#include "game/mob.h"
#include "game/mob_anim.h"
#include "game/mob_funcs.h"

struct S34 {
    int x;
    char pad[0x30];
};

struct S28 {
    int x;
    char pad[0x24];
};

struct P2 {
    int a;
    char *b;
};

int Mob_GetTrackLength(Mob *o, MobAnim *mobAnim, int k)
{
    int fl = mobAnim->flags & 2;
    P2 *p = &((P2 *)mobAnim->tracks)[k];
    char *b = p->b;
    int a = p->a;
    if (fl)
        return ((S34 *)b)[a - 1].x + o->extraFrames;
    return ((S28 *)b)[a - 1].x + o->extraFrames;
}
