#ifndef GAME_DUNGEON_DAMAGE_FUNCS_H
#define GAME_DUNGEON_DAMAGE_FUNCS_H

struct DungeonDamage;
struct Vec3WA;

extern "C" {
int DungeonDamage_Add(DungeonDamage *dungeonDamage, void *p1, int p2, int p3, int p4, int p5, int arg6, int arg7);
void DungeonDamage_Close(void);
void *DungeonDamage_Ctor(void *arg0);
void DungeonDamage_Draw(DungeonDamage *dungeonDamage);
void DungeonDamage_Dtor(DungeonDamage *dungeonDamage, int f);
void DungeonDamage_LoadAssets(DungeonDamage *dungeonDamage);
void DungeonDamage_Open(void);
void DungeonDamage_Show(Vec3WA *p0, int p1, int p2, int p3, int p4);
void DungeonDamage_Update(void *oArg);
}

#endif
