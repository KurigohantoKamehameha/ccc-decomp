#include "game/addr.h"
#include "game/actor.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/block_cell.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/dungeon_map.h"
#include "game/field_effect_funcs.h"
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
#include "game/actor_flags.h"
#include "game/field_status.h"
#include "game/sound.h"
#include "game/field_obj.h"

int BgField_IsCurrentServantName(void)
{
    Addr r0 = BgField_Get();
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

void BgField_LoadCurrentFld(FieldObj *fieldObj, int modelId)
{
    Addr r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    Field_LoadFld((BgField *)r0, fieldObj, modelId);
}

void BgField_UpdateCurrentVisibility(void *pos)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_UpdatePartFades((BgField *)bgField, (Vec3WA *)pos, 4.0f);
}

void BgField_DrawCurrentFaded(Addr arg)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_DrawFadedPartList((BgField *)bgField, arg, 4.0f);
}

void BgField_DrawCurrentAnimated(Addr arg)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_DrawAnimatedPartList((BgField *)bgField, arg, 4.0f);
}

void BgField_CheckTraps(Addr actor)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_CheckTrapsAt((BgField *)bgField, (Actor *)actor, 4.0f);
}

unsigned int BgField_CheckCurrentWalkable(const void *pos)
{
    void *bgField;
    double new_var3;
    void *new_var2;
    unsigned int result;
    bgField = (new_var2 = (void *)BgField_Get());
    new_var3 = 4.0;
    if (bgField == (void *)0x0) {
        do {
        } while (0);
        return 0xffffffff;
    }
    result = new_var3;
    result = BgField_CheckWalkable((BgField *)bgField, (Vec3 *)((float *)pos), result);
    return result;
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

void BgField_SetCurrentModelFlags(int index, int flags)
{
    if (index < 0) {
        return;
    }
    Addr bgField = BgField_Get();
    if (bgField == 0) {
        return;
    }
    BgField_SetModelFlags((BgField *)bgField, index, flags);
}

BgLight *BgField_GetLight(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return &bgField->light;
}

void BgField_SetLightBox(int lightBox)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (bgField != 0) {
        bgField->light.lightBox = lightBox;
    }
}

Addr BgField_GetLightBox(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return bgField->light.lightBox;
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

void BgField_StartCurrentModelFade(int index, int duration, float start, float end)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_StartModelFade((BgField *)bgField, index, duration, start, end);
}

void BgField_ApplyCurrentFog(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ApplyFog((BgField *)p);
}

void BgField_ApplyCurrentParam(int id)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_ApplyParam((BgField *)bgField, id);
}

Addr BgField_GetCurrentModel(int index)
{
    Addr bgField;
    Addr result;

    bgField = BgField_Get();
    result = 0;
    if (bgField != 0) {
        result = BgField_GetModel((void *)bgField, index);
    }
    return result;
}

void BgField_SetCurrentModelScroll(int index, float speed)
{
    Addr bgField = BgField_Get();
    if (bgField == 0) {
        return;
    }
    BgField_SetModelScroll(speed, bgField, index);
}

void BgField_StartCurrentPaletteAnim(int index, Addr texName, int row, int start, int backwards, int count, float speed)
{
    Addr bgField = BgField_Get();
    if (bgField == 0) {
        return;
    }
    BgField_StartPaletteAnim((BgField *)bgField, index, texName, row, start, backwards, count, speed);
}

void BgField_SetCurrentModelFrame(int index, int frame)
{
    Addr bgField = BgField_Get();
    if (bgField == 0) {
        return;
    }
    BgField_SetModelFrame((BgField *)bgField, index, frame);
}

void BgField_StartCurrentPaletteFade(int from, int to, int duration)
{
    Addr bgField = BgField_Get();
    if (bgField == 0) {
        return;
    }
    BgField_StartPaletteFade((BgField *)bgField, from, to, duration);
}

void BgField_DrawCurrentFrontModels(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawFrontModels((BgField *)p);
}

inline void Se(int id, bool f = false)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, f, 0, FULL_VOLUME, CENTER_PAN);
}

void BgField_CheckTrapsAt(BgField *bgField, Actor *actor, float cellSize)
{
    if (!(bgField->flags & BG_FIELD_TRAPS_ENABLED) || !(((int)g_GameState.flags) & GAME_DUNGEON) ||
        !(bgField->flags & BG_FIELD_HAS_MAP) || !bgField->map)
        return;
    // Original bug: tests the address of a field of the scene, which is never 0.
    if (!(Field_Get() + 0x160))
        return;
    DungeonMapGrid *grid = ((DungeonMapGrid *)bgField->map->grid);
    float ox = grid->originX, oz = grid->originZ;
    int cellX = (int)((actor->position.x - ox) / cellSize);
    int height = grid->height;
    int c0 = grid->width;
    int cellZ = (int)((actor->position.z - oz) / cellSize);
    DesignData_GetPartCount((DesignData *)bgField->map->design);
    if (cellX < 0 || cellX >= c0 || cellZ < 0 || cellZ >= height)
        return;
    DungeonMap *map = bgField->map;
    DungeonPartEntry *ents = ((DungeonPartEntry *)map->entries);
    BlockCell *cells = ((BlockCell *)map->cells);
    if (!ents)
        return;
    int k = c0 * cellZ + cellX;
    for (int i = 0; i < 1; i++) {
        int flags = ents[cells[k].indices[i]].part->flags;
        if (flags & BG_PART_POISON_TRAP) {
            if (FieldTrap_IsPoisonOn())
                continue;
            int effectId = 0x22C3000;
            Se(0x20F);
            FieldEffect_SpawnAt(effectId, &actor->position);
            FieldEffect_SpawnAt(0x2000050, &actor->position);
            FieldStatus_Add(-1, FIELD_STATUS_POISON, 0, 0);
            FieldTrap_SpawnPoison(actor);
            FieldTrap_SetPoisonOn();
            actor->stateFlags |= ACTOR_STATE_HAS_REACTION;
            actor->reactions |= ACTOR_REACTION_POISONED;
        } else if (flags & BG_PART_STUN_TRAP) {
            if (FieldTrap_IsStunOn())
                continue;
            int effectId = 0x22C3000;
            Se(0x210);
            FieldEffect_SpawnAt(effectId, &actor->position);
            FieldEffect_SpawnAt(0x200005A, &actor->position);
            actor->safeTime = 0x3C;
            FieldTrap_SpawnStunTrap(actor);
            actor->stateFlags |= ACTOR_STATE_HAS_REACTION;
            actor->reactions |= ACTOR_REACTION_STUNNED;
            FieldTrap_SetStunOn();
            FieldStatus_Add(-1, FIELD_STATUS_STUN, 0, 0);
        } else if (flags & BG_PART_ZONE_TRAP) {
            if (FieldTrap_IsZoneOn())
                continue;
            int effectId = 0x22C300A;
            Se(0x211);
            FieldEffect_SpawnAt(effectId, &actor->position);
            BgField_SpawnGroundEffect(bgField);
            FieldTrap_SetZoneOn();
            FieldStatus_Add(-1, FIELD_STATUS_ZONE, 0, 0);
        } else {
            if (!FieldTrap_IsZoneOn())
                continue;
            FieldTrap_ClearZoneOn();
            BgField_DeleteGroundEffect(bgField);
        }
    }
}

int BgField_CheckWalkable(BgField *bgField, Vec3 *pos, float radius)
{
    float minX, minZ, maxX, maxZ;
    if (!(((int)g_GameState.flags) & GAME_DUNGEON))
        return -1;
    if (!bgField->map)
        return -1;
    {
        BgPartEntry *prop = (BgPartEntry *)BgField_PartsBegin(bgField);
        BgPartEntry *end = (BgPartEntry *)BgField_PartsEnd(bgField);
        if (prop != end) {
            radius *= 0.5f;
            do {
                if (pos->x >= prop->position.x - radius && pos->x < prop->position.x + radius &&
                    pos->z >= prop->position.z - radius && pos->z < prop->position.z + radius) {
                    if (!strstr(prop->model->name, "flor_05_a_")) {
                        int flags = prop->flags;
                        if ((flags & BG_PART_HIDDEN) && !(flags & BG_PART_REMOVED) && !(flags & 0x40000) &&
                            !(flags & 0x80000) && !(flags & 0x100000) && !(flags & 0x200000) && !(flags & 0x400000) &&
                            !(flags & 0x800000))
                            return 0;
                    }
                }
                prop++;
            } while (prop != end);
        }
    }
    {
        BgAnimPartEntry *door = (BgAnimPartEntry *)BgField_AnimPartsBegin(bgField);
        BgAnimPartEntry *end = (BgAnimPartEntry *)BgField_AnimPartsEnd(bgField);
        maxZ = minZ = maxX = minX = 0.0f;
        for (; door != end; door++) {
            FieldModel *res = door->model;
            float angle = door->rotationY * 57.29578f;
            if (angle > 0.0f && angle < 90.0f)
                angle = 0.0f;
            else if (angle > 90.0f && angle < 180.0f)
                angle = 90.0f;
            else if (angle < 0.0f && angle > -90.0f)
                angle = 0.0f;
            else if (angle < -90.0f && angle > -180.0f)
                angle = -90.0f;
            if (strstr(res->name, "stairs_arch")) {
                if (angle == 0.0f || angle == -180.0f || angle == 180.0f) {
                    minX = door->position.x - 2.0f;
                    minZ = door->position.z - 0.5f;
                    maxX = door->position.x + 2.0f;
                    maxZ = door->position.z + 0.5f;
                } else if (angle == -90.0f || angle == 90.0f) {
                    minX = door->position.x - 0.5f;
                    minZ = door->position.z - 2.0f;
                    maxX = door->position.x + 0.5f;
                    maxZ = door->position.z + 2.0f;
                }
            } else {
                if (angle == 0.0f) {
                    minX = door->position.x - 2.0f;
                    minZ = door->position.z - 4.0f;
                    maxX = door->position.x + 2.0f;
                    maxZ = door->position.z;
                } else if (angle == -180.0f || angle == 180.0f) {
                    minX = door->position.x - 2.0f;
                    minZ = door->position.z;
                    maxX = door->position.x + 2.0f;
                    maxZ = door->position.z + 4.0f;
                } else if (angle == 90.0f) {
                    minX = door->position.x - 4.0f;
                    minZ = door->position.z - 2.0f;
                    maxX = door->position.x;
                    maxZ = door->position.z + 2.0f;
                } else if (angle == -90.0f) {
                    minX = door->position.x;
                    minZ = door->position.z - 2.0f;
                    maxX = door->position.x + 4.0f;
                    maxZ = door->position.z + 2.0f;
                }
            }
            if (pos->x >= minX && pos->x < maxX && pos->z >= minZ && pos->z < maxZ) {
                if (res && res->models && (res->flags & FIELD_MODEL_ANIMATED_PARTS))
                    return 0;
                if ((door->flags & BG_PART_HIDDEN) && !(door->flags & BG_PART_REMOVED))
                    return 0;
            }
        }
    }
    return 1;
}

void BgField_SetCurrentShapeVisible(int index, Addr name, unsigned char visible)
{
    Addr bgField = BgField_Get();
    if (bgField)
        BgField_SetShapeVisible(bgField, index, name, visible);
}

void BgField_PlayAllCurrentModels(bool paused)
{
    Addr bgField = BgField_Get();
    if (bgField)
        BgField_PlayAllModels((BgField *)bgField, paused);
}

void BgField_PlayCurrentModel(int index, bool paused)
{
    Addr bgField = BgField_Get();
    if (bgField)
        BgField_PlayModel((BgField *)bgField, index, paused);
}

void BgField_SetCurrentModelsLoop(bool loop)
{
    Addr bgField = BgField_Get();
    if (bgField)
        BgField_SetModelsLoop((BgField *)bgField, loop);
}

void BgField_SetCurrentModelLoop(int index, unsigned char loop)
{
    Addr bgField = BgField_Get();
    if (bgField)
        BgField_SetModelLoop(bgField, index, loop);
}
