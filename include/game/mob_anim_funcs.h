#ifndef GAME_MOB_ANIM_FUNCS_H
#define GAME_MOB_ANIM_FUNCS_H

struct MobAnim;

extern "C" {
char *MobAnim_GetTrackKeys(MobAnim *mobAnim, int n);
char *MobAnim_GetTracks(MobAnim *mobAnim);
}

#endif
