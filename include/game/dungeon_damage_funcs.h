#ifndef GAME_DUNGEON_DAMAGE_FUNCS_H
#define GAME_DUNGEON_DAMAGE_FUNCS_H

typedef struct DungeonDamage DungeonDamage;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonDamage_Add(DungeonDamage *dungeonDamage, void *p1, int p2, int p3, int p4, int p5, int arg6, int arg7);
void DungeonDamage_Close(void);
DungeonDamage *DungeonDamage_Ctor(DungeonDamage *damage);
void DungeonDamage_Draw(DungeonDamage *dungeonDamage);
void DungeonDamage_Dtor(DungeonDamage *dungeonDamage, int f);
void DungeonDamage_LoadAssets(DungeonDamage *dungeonDamage);
void DungeonDamage_Open(void);
void DungeonDamage_Show(Vec3WA *p0, int p1, int p2, int p3, int p4);
void DungeonDamage_Update(void *oArg);
#ifdef __cplusplus
}
#endif

#endif
