#include "game/actor.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/block_cell.h"
#include "game/design_data_funcs.h"
#include "game/dungeon_map.h"
#include "game/field_funcs.h"
#include "game/field_model.h"
#include "game/field_status_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/vec.h"

extern "C" {
void FieldEffect_SpawnAt(int, Vec3WA *);
extern char D_08A20174[1];
extern char D_08A20180[1];
}

int BgField_IsCurrentServantName(void)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = Field_IsServantName((void *)r0);
    return r1;
}

void BgField_UpdateCurrent(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_Update((BgField *)p);
}

void BgField_DrawCurrent(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_Draw((BgField *)p);
}

int BgField_GetId(void)
{
    BgField *r0 = (BgField *)BgField_Get();
    if (!(r0 == 0)) {
        return r0->id;
    }
    return -1;
}

void BgField_LoadCurrentFld(int p0, int p1)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    Field_LoadFld((BgField *)r0, (Actor *)p0, p1);
}

void BgField_UpdateCurrentVisibility(void *a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_UpdatePartFades((BgField *)t, (Vec3WA *)a, 4.0f);
}

void BgField_DrawCurrentFaded(int a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_DrawFadedPartList((BgField *)t, a, 4.0f);
}

void BgField_DrawCurrentAnimated(int a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_DrawAnimatedPartList((BgField *)t, a, 4.0f);
}

void BgField_CheckTraps(int a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_CheckTrapsAt((BgField *)t, (Actor *)a, 4.0f);
}

unsigned int BgField_CheckCurrentWalkable(const void *param_1)
{
    void *pvVar1;
    double new_var3;
    void *new_var2;
    unsigned int uVar2;
    pvVar1 = (new_var2 = (void *)BgField_Get());
    new_var3 = 4.0;
    if (pvVar1 == (void *)0x0) {
        do {
        } while (0);
        return 0xffffffff;
    }
    uVar2 = new_var3;
    uVar2 = BgField_CheckWalkable((BgField *)pvVar1, (Vec3 *)((float *)param_1), uVar2);
    return uVar2;
}

void BgField_RunFadedPass(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawFadedPass((BgField *)p);
}

void BgField_RunOpaquePass(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawOpaquePass((BgField *)p);
}

void BgField_RunAnimatedPass(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawAnimatedPass((BgField *)p);
}

void BgField_SetCurrentModelFlags(int p0, int p1)
{
    if (p0 < 0) {
        return;
    }
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelFlags((BgField *)r0, p0, p1);
}

BgLight *BgField_GetLight(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return &bgField->light;
}

struct S1;

struct S1 {
    char pad0[0xA0];
    int lightBox;
};

void BgField_SetLightBox(int p0)
{
    S1 *r0 = (S1 *)BgField_Get();
    if (r0 != 0) {
        r0->lightBox = p0;
        return;
    }
}

struct S {
    char pad[0xA0];
    int v;
};

int BgField_GetLightBox(void)
{
    S *p = (S *)BgField_Get();
    if (!p)
        return 0;
    return p->v;
}

void *BgField_GetFog(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((char *)&bgField->fogEnabled);
}

void *BgField_GetWave(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return bgField->wave;
}

void *BgField_GetPoisonRate(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((char *)&bgField->poisonRate);
}

int BgField_GetBaseAmbient(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return bgField->baseAmbient;
}

void BgField_StartCurrentModelFade(int a, int b, float x, float y)
{
    void *bg = (void *)BgField_Get();
    if (bg)
        BgField_StartModelFade((BgField *)bg, a, b, x, y);
}

void BgField_ApplyCurrentFog(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ApplyFog((BgField *)p);
}

void BgField_ApplyCurrentParam(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ApplyParam((BgField *)p, a);
}

int BgField_GetCurrentModel(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = BgField_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = BgField_GetModel((void *)temp_v0, arg0);
    }
    return var_v0;
}

void BgField_SetCurrentModelScroll(int p0, float x0)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelScroll(x0, r0, p0);
}

void BgField_StartCurrentPaletteAnim(int p0, int p1, int p2, int p3, int p4, int p5, float x0)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_StartPaletteAnim((BgField *)r0, p0, p1, p2, p3, p4, p5, x0);
}

void BgField_SetCurrentModelFrame(int p0, int p1)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_SetModelFrame((BgField *)r0, p0, p1);
}

void BgField_StartCurrentPaletteFade(int p0, int p1, int p2)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_StartPaletteFade((BgField *)r0, p0, p1, p2);
}

void BgField_DrawCurrentFrontModels(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawFrontModels((BgField *)p);
}

struct Ref {
    char p[0x24];
    int flags;
};

struct Ent {
    char p[24];
    Ref *ref;
};

inline void Se(int id, bool f = false)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, f, 0, 0x7F, 0x40);
}

void BgField_CheckTrapsAt(BgField *bgField, Actor *actor, float size)
{
    if (!(bgField->flags & 4) || !(((int)g_GameState.flags) & GAME_DUNGEON) || !(bgField->flags & 1) ||
        !((DungeonMap *)bgField->map))
        return;
    if (!(Field_Get() + 0x160))
        return;
    DungeonMapGrid *grid = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
    float ox = grid->originX, oz = grid->originZ;
    int c1 = (int)((actor->position.x - ox) / size);
    int h = grid->height;
    int c0 = grid->width;
    int c2 = (int)((actor->position.z - oz) / size);
    DesignData_GetPartCount((DesignData *)(((DungeonMap *)bgField->map)->design));
    if (c1 < 0 || c1 >= c0 || c2 < 0 || c2 >= h)
        return;
    DungeonMap *map = ((DungeonMap *)bgField->map);
    Ent *ents = ((Ent *)map->entries);
    BlockCell *cells = ((BlockCell *)map->cells);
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
            FieldEffect_SpawnAt(fx, &actor->position);
            FieldEffect_SpawnAt(0x2000050, &actor->position);
            FieldStatus_Add(-1, 3, 0, 0);
            FieldTrap_SpawnPoison(actor);
            FieldTrap_SetPoisonOn();
            actor->stateFlags |= 0x20;
            actor->reactions |= 0x80;
        } else if (fl & 0x2000000) {
            if (FieldTrap_IsStanOn())
                continue;
            int fx = 0x22C3000;
            Se(0x210);
            FieldEffect_SpawnAt(fx, &actor->position);
            FieldEffect_SpawnAt(0x200005A, &actor->position);
            actor->safeTime = 0x3C;
            FieldTrap_SpawnStanTrap(actor);
            actor->stateFlags |= 0x20;
            actor->reactions |= 0x100;
            FieldTrap_SetStanOn();
            FieldStatus_Add(-1, 4, 0, 0);
        } else if (fl & 0x4000000) {
            if (FieldTrap_IsZoneOn())
                continue;
            int fx = 0x22C300A;
            Se(0x211);
            FieldEffect_SpawnAt(fx, &actor->position);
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

typedef struct Prop {
    FieldModel *res;
    int f4;
    int flags;
    int fC;
    Vec3 rot;
    int f1C;
    Vec3 pos;
    int f2C;
} Prop;

typedef struct Door {
    FieldModel *res;
    int f4;
    int flags;
    int fC;
    float angle;
    int f14[3];
    Vec3 pos;
    char p2C[0x234];
} Door;

int BgField_CheckWalkable(BgField *self, Vec3 *pos, float radius)
{
    float minX, minZ, maxX, maxZ;
    if (!(((int)g_GameState.flags) & GAME_DUNGEON))
        return -1;
    if (!self->map)
        return -1;
    {
        Prop *prop = (Prop *)BgField_PartsBegin(self);
        Prop *end = (Prop *)BgField_PartsEnd(self);
        if (prop != end) {
            radius *= 0.5f;
            do {
                if (pos->x >= prop->pos.x - radius && pos->x < prop->pos.x + radius && pos->z >= prop->pos.z - radius &&
                    pos->z < prop->pos.z + radius) {
                    if (!strstr(prop->res->name, D_08A20174)) {
                        int f = prop->flags;
                        if ((f & 0x2000) && !(f & 0x10000) && !(f & 0x40000) && !(f & 0x80000) && !(f & 0x100000) &&
                            !(f & 0x200000) && !(f & 0x400000) && !(f & 0x800000))
                            return 0;
                    }
                }
                prop++;
            } while (prop != end);
        }
    }
    {
        Door *door = (Door *)BgField_AnimPartsBegin(self);
        Door *end = (Door *)BgField_AnimPartsEnd(self);
        maxZ = minZ = maxX = minX = 0.0f;
        for (; door != end; door++) {
            FieldModel *res = door->res;
            float a = door->angle * 57.29578f;
            if (a > 0.0f && a < 90.0f)
                a = 0.0f;
            else if (a > 90.0f && a < 180.0f)
                a = 90.0f;
            else if (a < 0.0f && a > -90.0f)
                a = 0.0f;
            else if (a < -90.0f && a > -180.0f)
                a = -90.0f;
            if (strstr(res->name, D_08A20180)) {
                if (a == 0.0f || a == -180.0f || a == 180.0f) {
                    minX = door->pos.x - 2.0f;
                    minZ = door->pos.z - 0.5f;
                    maxX = door->pos.x + 2.0f;
                    maxZ = door->pos.z + 0.5f;
                } else if (a == -90.0f || a == 90.0f) {
                    minX = door->pos.x - 0.5f;
                    minZ = door->pos.z - 2.0f;
                    maxX = door->pos.x + 0.5f;
                    maxZ = door->pos.z + 2.0f;
                }
            } else {
                if (a == 0.0f) {
                    minX = door->pos.x - 2.0f;
                    minZ = door->pos.z - 4.0f;
                    maxX = door->pos.x + 2.0f;
                    maxZ = door->pos.z;
                } else if (a == -180.0f || a == 180.0f) {
                    minX = door->pos.x - 2.0f;
                    minZ = door->pos.z;
                    maxX = door->pos.x + 2.0f;
                    maxZ = door->pos.z + 4.0f;
                } else if (a == 90.0f) {
                    minX = door->pos.x - 4.0f;
                    minZ = door->pos.z - 2.0f;
                    maxX = door->pos.x;
                    maxZ = door->pos.z + 2.0f;
                } else if (a == -90.0f) {
                    minX = door->pos.x;
                    minZ = door->pos.z - 2.0f;
                    maxX = door->pos.x + 4.0f;
                    maxZ = door->pos.z + 2.0f;
                }
            }
            if (pos->x >= minX && pos->x < maxX && pos->z >= minZ && pos->z < maxZ) {
                if (res && res->models && (res->flags & 1))
                    return 0;
                if ((door->flags & 0x2000) && !(door->flags & 0x10000))
                    return 0;
            }
        }
    }
    return 1;
}
