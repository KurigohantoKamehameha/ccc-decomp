#include "game/mob_anim_funcs.h"

char *MobAnim_GetTracks(MobAnim *mobAnim)
{
    char *p = (char *)mobAnim;
    unsigned int off = 16;
    return p + off;
}
