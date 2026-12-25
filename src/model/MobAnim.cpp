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

char *MobAnim_GetTrackKeys(MobAnim *mobAnim, int trackIndex)
{
    int keyCount = 0;
    int i;
    char *base;
    for (i = 0; i < trackIndex; i++)
        keyCount += ((P *)mobAnim->tracks)[i].a;
    base = (char *)(mobAnim->trackCount * 8 + (int)mobAnim) + 0x10;
    if (mobAnim->flags & 2)
        return base + keyCount * 0x34;
    return base + keyCount * 0x28;
}
