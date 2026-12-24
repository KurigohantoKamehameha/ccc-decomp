#include "game/dungeon_map.h"
#include "game/save.h"
#include "game/block_cell.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/actor.h"
#include "game/game_flags.h"

struct Ref {
    char p[0x24];
    int flags;
};

struct Ent {
    char p[24];
    Ref *ref;
};

extern "C" {
extern GameState g_GameState;
extern void *g_Sound;
char *Field_Get(void);
int DesignData_GetPartCount(void *);
bool FieldTrap_IsPoisonOn(void);
bool FieldTrap_IsStanOn(void);
bool FieldTrap_IsZoneOn(void);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void FieldEffect_SpawnAt(int, Vec3WA *);
void FieldStatus_Add(int, int, int, int);
void FieldTrap_SpawnPoison(Actor *);
void FieldTrap_SetPoisonOn(void);
void FieldTrap_SpawnStanTrap(Actor *);
void FieldTrap_SetStanOn(void);
void BgField_SpawnGroundEffect(BgField *);
void FieldTrap_SetZoneOn(void);
void FieldTrap_ClearZoneOn(void);
void BgField_DeleteGroundEffect(BgField *);
}

inline void Se(int id, bool f = false)
{
    Sound_PlaySeIndex(g_Sound, id, f, 0, 0x7F, 0x40);
}

extern "C" void BgField_CheckTrapsAt(BgField *bgField, Actor *a, float size)
{
    if (!(bgField->flags & 4) || !(((int)g_GameState.flags) & GAME_DUNGEON) || !(bgField->flags & 1) || !((DungeonMap *)bgField->map))
        return;
    if (!(Field_Get() + 0x160))
        return;
    DungeonMapGrid *g = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
    float ox = g->originX, oz = g->originZ;
    int c1 = (int)((a->position.x - ox) / size);
    int h = g->height;
    int c0 = g->width;
    int c2 = (int)((a->position.z - oz) / size);
    DesignData_GetPartCount(((DungeonMap *)bgField->map)->design);
    if (c1 < 0 || c1 >= c0 || c2 < 0 || c2 >= h)
        return;
    DungeonMap *m = ((DungeonMap *)bgField->map);
    Ent *ents = ((Ent *)m->entries);
    BlockCell *cells = ((BlockCell *)m->cells);
    if (!ents)
        return;
    int k = c0 * c2 + c1;
    for (int i = 0; i < 1; i++) {
        int fl = ents[cells[k].indices[i]].ref->flags;
        if (fl & 0x1000000) {
            if (FieldTrap_IsPoisonOn())
                continue;
            int fx = 0x22C3000;
            Se(0x20F);
            FieldEffect_SpawnAt(fx, &a->position);
            FieldEffect_SpawnAt(0x2000050, &a->position);
            FieldStatus_Add(-1, 3, 0, 0);
            FieldTrap_SpawnPoison(a);
            FieldTrap_SetPoisonOn();
            a->stateFlags |= 0x20;
            a->reactions |= 0x80;
        } else if (fl & 0x2000000) {
            if (FieldTrap_IsStanOn())
                continue;
            int fx = 0x22C3000;
            Se(0x210);
            FieldEffect_SpawnAt(fx, &a->position);
            FieldEffect_SpawnAt(0x200005A, &a->position);
            a->safeTime = 0x3C;
            FieldTrap_SpawnStanTrap(a);
            a->stateFlags |= 0x20;
            a->reactions |= 0x100;
            FieldTrap_SetStanOn();
            FieldStatus_Add(-1, 4, 0, 0);
        } else if (fl & 0x4000000) {
            if (FieldTrap_IsZoneOn())
                continue;
            int fx = 0x22C300A;
            Se(0x211);
            FieldEffect_SpawnAt(fx, &a->position);
            BgField_SpawnGroundEffect(bgField);
            FieldTrap_SetZoneOn();
            FieldStatus_Add(-1, 0x2E, 0, 0);
        } else {
            if (!FieldTrap_IsZoneOn())
                continue;
            FieldTrap_ClearZoneOn();
            BgField_DeleteGroundEffect(bgField);
        }
    }
}