#ifndef GAME_MOB_FUNCS_H
#define GAME_MOB_FUNCS_H

typedef struct Mat4 Mat4;
typedef struct Mob Mob;
typedef struct MobAnim MobAnim;
typedef struct MobAnimEntry MobAnimEntry;
typedef struct MobKey MobKey;
typedef struct MobLayout MobLayout;

#ifdef __cplusplus
extern "C" {
#endif
void Mob_DrawParts(MobLayout *mobLayout, float x, float y, int c, int d);
void Mob_FindKeys(Mob *mob, MobAnim *anim, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset);
int Mob_GetLength(Mob *mob);
int Mob_GetTrackLength(Mob *mob, MobAnim *mobAnim, int trackIndex);
void Mob_LerpKey(Mob *self, void *dst, void *prev, void *next, float len, float t);
void Mob_LerpShortKey(Mob *self, MobKey *out, const MobKey *prev, const MobKey *next, float dur, float t);
MobKey *Mob_SampleTrack(Mob *mob, MobKey *key, MobAnim *anim, int track, int time, int unused);
MobAnimEntry *Mob_StartAnim(Mob *mob, int pack, int id, int frame);
void Mob_UpdateParts(MobLayout *mobLayout, int unused, Mat4 *matrix, Mat4 *out);
#ifdef __cplusplus
}
#endif

#endif
