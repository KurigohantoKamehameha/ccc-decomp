#ifndef GAME_DUNGEON_DAMAGE_FUNCS_H
#define GAME_DUNGEON_DAMAGE_FUNCS_H

typedef struct DungeonDamage DungeonDamage;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonDamage_Add(DungeonDamage *damage, Vec3WA *position, int amount, int color, int delay, int secondDigits, int unused, int unused2);
void DungeonDamage_Close(void);
DungeonDamage *DungeonDamage_Ctor(DungeonDamage *damage);
void DungeonDamage_Draw(DungeonDamage *dungeonDamage);
void DungeonDamage_Dtor(DungeonDamage *dungeonDamage, int flags);
void DungeonDamage_LoadAssets(DungeonDamage *dungeonDamage);
void DungeonDamage_Open(void);
void DungeonDamage_Show(Vec3WA *position, int amount, int color, int delay, int secondDigits);
void DungeonDamage_Update(DungeonDamage *damage);
#ifdef __cplusplus
}
#endif

#endif
