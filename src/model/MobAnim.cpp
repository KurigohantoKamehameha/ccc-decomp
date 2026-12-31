#include "game/addr.h"
#include "game/mob.h"
#include "game/mob_anim.h"
#include "game/mob_anim_funcs.h"

char *MobAnim_GetTracks(MobAnim *mobAnim)
{
    char *p = (char *)mobAnim;
    unsigned int off = 16;
    return p + off;
}

char *MobAnim_GetTrackKeys(MobAnim *mobAnim, int trackIndex)
{
    int keyCount = 0;
    int i;
    char *base;
    for (i = 0; i < trackIndex; i++)
        keyCount += mobAnim->tracks[i].keyCount;
    base = (char *)(mobAnim->trackCount * 8 + (Addr)mobAnim) + 0x10;
    if (mobAnim->flags & MOB_ANIM_FULL_KEYS)
        return base + keyCount * sizeof(MobKey);
    return base + keyCount * sizeof(MobKeyShort);
}
