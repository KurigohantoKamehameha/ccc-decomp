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
void Mob_FindKeys(Mob *s, MobAnim *track, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset);
int Mob_GetLength(Mob *m);
int Mob_GetTrackLength(Mob *o, MobAnim *mobAnim, int k);
void Mob_LerpKey(Mob *self, void *d, void *a, void *b, float len, float t);
void Mob_LerpWideKey(Mob *self, MobKey *mobKey, const MobKey *mobKey2, const MobKey *mobKey22, float dur, float t);
MobKey *Mob_SampleTrack(Mob *mob, MobKey *key, MobAnim *anim, int track, int time, int unused);
MobAnimEntry *Mob_StartAnim(Mob *o, int pack, int id, int frame);
void Mob_UpdateParts(MobLayout *mobLayout, int u, Mat4 *m, Mat4 *out);
#ifdef __cplusplus
}
#endif

#endif
