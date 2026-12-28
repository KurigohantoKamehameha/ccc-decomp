#ifndef GAME_MOB_ANIM_FUNCS_H
#define GAME_MOB_ANIM_FUNCS_H

typedef struct MobAnim MobAnim;

#ifdef __cplusplus
extern "C" {
#endif
char *MobAnim_GetTrackKeys(MobAnim *mobAnim, int trackIndex);
char *MobAnim_GetTracks(MobAnim *mobAnim);
#ifdef __cplusplus
}
#endif

#endif
