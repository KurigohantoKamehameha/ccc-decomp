#ifndef GAME_MOB_FUNCS_H
#define GAME_MOB_FUNCS_H

struct LayoutRes;
struct Mat4;
struct Mob;
struct MobAnim;
struct MobAnimEntry;
struct MobKey;
struct MobLayout;
struct Script;
struct Track;
struct Vec2A;
struct Vec3A;

extern "C" {
void Mob_ClearPartFlags(Script *script, int flags);
Mob *Mob_CreateOrFail(int slots, Script *script, int cap, unsigned int flags, void *source);
int Mob_Delete(Mob *mob);
void Mob_Draw(Script *script, float x, float y, int a);
void Mob_DrawParts(MobLayout *mobLayout, float x, float y, int c, int d);
void Mob_FindKeys(Mob *s, Track *track, int idx, void *prev, void *next, int time, int *prevOffset, int *nextOffset);
int Mob_FindPart(Script *script, const char *name);
int Mob_GetFlags(Mob *mob);
int Mob_GetLength(Mob *m);
int Mob_GetPartCount(Script *script);
int Mob_GetPartImage(Script *script, int part, int index);
int Mob_GetPartMatrix(Script *script, int part, float **mtx);
void Mob_GetPartPos(Script *script, int part, void *pos);
int Mob_GetPartPriority(Script *script, int part);
int Mob_GetTrackLength(Mob *o, MobAnim *mobAnim, int k);
void Mob_LerpKey(Mob *self, void *d, void *a, void *b, float len, float t);
void Mob_LerpWideKey(Mob *self, MobKey *mobKey, const MobKey *mobKey2, const MobKey *mobKey22, float dur, float t);
void Mob_MoveRootParts(Script *script, const Vec3A *offset);
void Mob_NegatePriorities(Script *script);
int Mob_Play(Mob *mob, int anim, int slot, int loop);
int Mob_ResetPartMatrix(Script *script, int part);
void Mob_RestorePriorities(Script *script);
void Mob_SetFrame(Script *script, int frame);
void Mob_SetPartFlags(Script *script, int flags);
void Mob_SetPartFrame(Script *script, int part, int frame);
void Mob_SetPartImage(Script *script, int part, int index, int image);
int Mob_SetPartMatrix(Script *script, int part, const float *mtx);
void Mob_SetPartOffset(Script *script, int part, const void *offset);
void Mob_SetPartPos(Script *script, int part, const void *pos);
void Mob_SetPartPriority(Script *script, int part, int priority);
void Mob_SetPartScale(Script *script, int part, const Vec2A *scale);
void Mob_SetPriority(Script *script, int priority);
void Mob_SetTime(Mob *mob, int time);
void Mob_SetVar(LayoutRes *res, int var, int value);
MobAnimEntry *Mob_StartAnim(Mob *o, int pack, int id, int frame);
void Mob_Update(Mob *mob);
void Mob_UpdateOwnerParts(Mob *mob);
void Mob_UpdateParts(MobLayout *mobLayout, int u, Mat4 *m, Mat4 *out);
}

#endif
