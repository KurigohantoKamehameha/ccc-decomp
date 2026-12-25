#include "game/mob_anim.h"
#include "game/mob_anim_funcs.h"

char *MobAnim_GetTracks(MobAnim *mobAnim)
{
    char *p = (char *)mobAnim;
    unsigned int off = 16;
    return p + off;
}

struct P {
    int a;
    char *b;
};

char *MobAnim_GetTrackKeys(MobAnim *mobAnim, int n)
{
    int s = 0;
    int i;
    char *b;
    for (i = 0; i < n; i++)
        s += ((P *)mobAnim->tracks)[i].a;
    b = (char *)(mobAnim->trackCount * 8 + (int)mobAnim) + 0x10;
    if (mobAnim->flags & 2)
        return b + s * 0x34;
    return b + s * 0x28;
}
