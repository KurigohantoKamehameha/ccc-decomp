#include "game/ref.h"
#include "game/addr.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/area_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/bg_anim_part_list_funcs.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/bg_field_globals.h"
#include "game/bg_field_model.h"
#include "game/bg_part_list_funcs.h"
#include "game/block_cell.h"
#include "game/camera_globals.h"
#include "game/chara_res_funcs.h"
#include "game/collision_funcs.h"
#include "game/color.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/dungeon_map.h"
#include "game/effect_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_model.h"
#include "game/field_obj.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/model.h"
#include "game/model_clip_funcs.h"
#include "game/model_data.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/palette_list_funcs.h"
#include "game/part_collision.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/gu.h"
#include "game/render_queue.h"
#include "game/field_scene.h"

using namespace vec_ops;

struct V {
    float x, y, z;
    int w;

    V() {}

    V(float a, float b, float c) : x(a), y(b), z(c) {}

    V(const Vec3 &p) : x(p.x), y(p.y), z(p.z) {}
};

struct A {
    char p[0xA40];
    V pos;
};

struct CameraView {
    char p[0x330];
    Vec3 pos;
    char q[0x3BC - 0x33C];
    int kind;
};

void BgField_DrawFadedParts(int arg0)
{
    V pos(0.0f, 0.0f, 0.0f);
    A *actor = (A *)Actor_FindByKind(((CameraView *)g_Camera)->kind);
    if (actor)
        pos = actor->pos;
    else
        pos = V(((CameraView *)g_Camera)->pos);
    if (BgField_IsDrawStep())
        BgField_DrawCurrentFaded((Addr)&pos);
}

void BgField_DrawAnimatedParts(int arg0)
{
    V pos(0.0f, 0.0f, 0.0f);
    A *actor = (A *)Actor_FindByKind(((CameraView *)g_Camera)->kind);
    if (actor)
        pos = actor->pos;
    else
        pos = V(((CameraView *)g_Camera)->pos);
    if (BgField_IsDrawStep())
        BgField_DrawCurrentAnimated((Addr)&pos);
}

void BgField_ClearPartFades(BgField *bgField)
{
    DungeonMap *map;
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (!(map = bgField->map))
        return;
    {
        DungeonPartEntry *entries = (DungeonPartEntry *)map->entries;
        int i, count = DesignData_GetPartCount((DesignData *)map->design);
        for (i = 0; i < count; i++) {
            entries[i].state = 0;
            entries[i].instant = 0;
            entries[i].alpha = 0.0f;
        }
    }
}

void BgField_InitParts(BgField *bgField)
{
    if (bgField->map) {
        int count = DesignData_GetPartCount((DesignData *)bgField->map->design);
        DungeonPartEntry *slot = (DungeonPartEntry *)bgField->map->entries;
        for (int i = 0; i < count; i++) {
            slot[i].part = DesignData_GetPart((DesignData *)bgField->map->design, i);
            slot[i].state = 0;
            slot[i].on = 0;
            slot[i].instant = 0;
        }
    }
}

static inline void SetModelPos(Model *model, const float *pos)
{
    if (pos) {
        model->position.x = pos[0];
        model->position.y = pos[1];
        model->position.z = pos[2];
    }
}

static inline void SetModelRotY(Model *model, float rotY)
{
    model->rotation.y = rotY;
}

static inline UAddr MakeColor(unsigned char a)
{
    return ((unsigned int)a << 24) | 0x9B9B9B;
}

void BgField_DrawOpaquePartList(BgField *bgField, void *arg1)
{
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & BG_FIELD_HIDDEN)
        return;
    if (!bgField->map)
        return;
    Addr status = (Addr)sceGuGetAllStatus();
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    sceGuSetStatus(GU_CULL_FACE, 0);
    sceGuSetStatus(GU_DEPTH_TEST, 1);
    sceGuSetStatus(GU_TEXTURE, 1);
    sceGuSetStatus(GU_FOG, 0);
    sceGuDepthMask(1);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuSetStatus(GU_FRAGMENT_2X, 1);
    ModelClip_UpdatePlanes();
    BgPartEntry *it = (BgPartEntry *)BgField_PartsBegin(bgField);
    BgPartEntry *end = (BgPartEntry *)BgField_PartsEnd(bgField);
    while (it != end) {
        if (it) {
            FieldModel *holder = it->model;
            if (holder) {
                if ((it->flags & BG_PART_HIDDEN) || (it->flags & BG_PART_REMOVED)) {
                    it++;
                    continue;
                }
                SetModelPos(&holder->models->model, &it->position.x);
                SetModelRotY(&holder->models->model, it->rotationY);
                if (it->alpha < 1.0f) {
                    it++;
                    continue;
                }
                sceGuAmbient((int *)MakeColor((unsigned char)(it->alpha * 255.0f)));
                Model_DrawLists(&holder->models->model);
            }
        }
        it++;
    }
    sceGuSetAllStatus((void *)status);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuDepthMask(0);
}

void BgField_DrawFadedPartList(BgField *bgField, Addr arg1, float arg2)
{
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & BG_FIELD_HIDDEN)
        return;
    if (!bgField->map)
        return;
    Addr status = (Addr)sceGuGetAllStatus();
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    sceGuSetStatus(GU_CULL_FACE, 0);
    sceGuSetStatus(GU_DEPTH_TEST, 1);
    sceGuSetStatus(GU_TEXTURE, 1);
    sceGuSetStatus(GU_FOG, 0);
    sceGuDepthMask(1);
    sceGuTexFilter(GU_LINEAR, GU_LINEAR);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuSetStatus(GU_FRAGMENT_2X, 1);
    ModelClip_UpdatePlanes();
    BgPartEntry *it = (BgPartEntry *)BgField_PartsBegin(bgField);
    BgPartEntry *end = (BgPartEntry *)BgField_PartsEnd(bgField);
    while (it != end) {
        if (it) {
            FieldModel *holder = it->model;
            if (holder) {
                if ((it->flags & BG_PART_HIDDEN) || (it->flags & BG_PART_REMOVED)) {
                    it++;
                    continue;
                }
                SetModelPos(&holder->models->model, &it->position.x);
                SetModelRotY(&holder->models->model, it->rotationY);
                if (it->alpha == 1.0f) {
                    it++;
                    continue;
                }
                sceGuAmbient((int *)MakeColor((unsigned char)(it->alpha * 255.0f)));
                Model_DrawLists(&holder->models->model);
            }
        }
        it++;
    }
    sceGuSetAllStatus((void *)status);
    sceGuDepthMask(0);
}

void BgField_DrawAnimatedPartList(BgField *bgField, Addr arg1, float arg2)
{
    BgAnimPartEntry *entry;
    BgAnimPartEntry *end;
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & BG_FIELD_HIDDEN)
        return;
    if (!bgField->map)
        return;
    entry = (BgAnimPartEntry *)BgField_AnimPartsBegin(bgField);
    end = (BgAnimPartEntry *)BgField_AnimPartsEnd(bgField);
    for (; entry != end; entry++) {
        if (entry) {
            FieldModel *res = entry->model;
            if (res) {
                Model *model = &entry->modelData;
                Vec3 *pos = &entry->position;
                if (!entry->modelData.data) {
                    Model_InitFrom(model, &res->models->model, res->models->model.flags, 0);
                    Model_CopyAnims(model, &res->models->model);
                }
                if (pos) {
                    entry->modelData.position.x = pos->x;
                    entry->modelData.position.y = pos->y;
                    entry->modelData.position.z = pos->z;
                }
                entry->modelData.rotation.y = entry->rotationY;
                Model_SetScale(model, 0.1f);
                entry->modelData.alpha = (int)(entry->alpha * 255.0f);
                entry->modelData.flags |= MODEL_ALPHA_SET;
                Model_BuildYawMatrix(model, entry->rotationY);
                Model_DrawLists(model);
            }
        }
    }
}

void BgField_DrawFadedPass(BgField *bgField)
{
    int r0 = CharaRes_AllReady();
    if (r0 == 0) {
        return;
    }
    if (bgField->map == 0) {
        return;
    }
    int r1 = Field_HasFlag(FIELD_MAP_HIDDEN);
    if (r1 != 0) {
        return;
    }
    BgField_DrawFadedParts(0);
}

void BgField_SetModelFlags(BgField *bgField, int index, int flags)
{
    if (bgField->models)
        ((BgFieldModel *)bgField->models)[index].flags = flags;
}

void BgField_StartModelFade(BgField *bgField, int index, int duration, float start, float end)
{
    BgFieldModel *entry = &((BgFieldModel *)bgField->models)[index];
    if (entry) {
        entry->fadeActive = 1;
        entry->fadeFrom = start;
        entry->fadeTo = end;
        entry->fadeTime = 0;
        entry->fadeDuration = duration;
        entry->model.alpha = (int)(start * 255.0f);
        entry->model.flags |= MODEL_ALPHA_SET;
    }
}

void BgField_SetShapeVisible(Addr bgField, int index, UAddr name, unsigned char visible)
{
    BgFieldModel *model = &((BgFieldModel *)((BgField *)bgField)->models)[index];
    if (model && (model->flags & BG_MODEL_SHOWN)) {
        Model_ShowMesh(&model->model, (const char *)name, visible);
    }
}

void BgField_SetModelScroll(float speed, Addr bgField, int index)
{
    BgFieldModel *model = &((BgFieldModel *)((BgField *)bgField)->models)[index];
    if (model && (model->flags & BG_MODEL_SHOWN)) {
        Model_SetUvAnimSpeed(&model->model, speed);
        Model_SetColorAnimSpeed(&model->model, speed);
        Model_SetMaterialAnimSpeed(&model->model, speed);
    }
}

Addr BgField_GetModel(void *bgField, int index)
{
    if (index < 5) {
        return (Addr) & ((BgFieldModel *)((BgField *)bgField)->models)[index].model;
    }
    return 0;
}

int BgField_IsDungeon(BgField *bgField)
{
    return Area_IsDungeon((Addr)((void *)AS_POINTER(bgField->id)));
}

static inline void SetMotionPaused(BgFieldModel *model, unsigned char v)
{
    model->model.motionPaused = v;
}

static inline void SetSpeedScale(BgFieldModel *model, float v)
{
    model->model.speedScale = v;
}

void BgField_PlayAllModels(BgField *bgField, bool paused)
{
    int i;
    BgFieldModel *model = 0;
    for (i = 0; i < 5; i++) {
        model = &((BgFieldModel *)bgField->models)[i];
        if (!model)
            continue;
        if (!(model->flags & BG_MODEL_SHOWN))
            continue;
        if (model->model.motion) {
            model->model.frame = Motion_GetLength((Motion *)model->model.motion) <= 0.0f
                                     ? Motion_GetLength((Motion *)model->model.motion)
                                     : 0.0f;
            if (paused)
                SetSpeedScale(model, 0.0f);
            else
                SetSpeedScale(model, 1.0f);
            Model_Update(&model->model);
        }
        SetMotionPaused(model, paused);
    }
}

static inline void SetModelLoop(BgFieldModel *model, int v)
{
    *(bool *)&model->model.loop = v;
}

void BgField_SetModelsLoop(BgField *bgField, bool loop)
{
    for (int i = 0; i < 5; i++) {
        BgFieldModel *model = &((BgFieldModel *)bgField->models)[i];
        if (model && (model->flags & BG_MODEL_SHOWN))
            SetModelLoop(model, loop);
    }
}

void BgField_SetModelLoop(Addr bgField, int index, unsigned char loop)
{
    BgFieldModel *model = &((BgFieldModel *)((BgField *)bgField)->models)[index];
    if (model && (model->flags & BG_MODEL_SHOWN)) {
        model->model.loop = loop != 0;
    }
}

void BgField_SetModelFrame(BgField *bgField, int index, int frame)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    if (model != 0 && (model->flags & BG_MODEL_SHOWN)) {
        float clampedFrame = (float)frame;
        if (clampedFrame >= Motion_GetLength((Motion *)model->model.motion)) {
            clampedFrame = Motion_GetLength((Motion *)model->model.motion);
        }
        model->model.frame = clampedFrame;
    }
}

void BgField_StartPaletteFade(BgField *bgField, int from, int to, int duration)
{
    int i;
    for (i = 0; i < 5; i++) {
        BgFieldModel *model = &((BgFieldModel *)bgField->models)[i];
        if (model && (model->flags & BG_MODEL_SHOWN)) {
            ModelData *data = (ModelData *)model->model.data;
            Addr x = (Addr)model->model.textures;
            if (data == 0 || x == 0)
                continue;
            PaletteList_CopyFromTextures((PaletteList *)&bgField->palettes[i], (void *)x, data->textureCount, 0);
        }
    }
    // Original bug: paletteTime is not set back, so the next fade starts where the last one ended.
    bgField->paletteFrom = from;
    bgField->paletteTo = to;
    bgField->paletteDuration = duration;
    bgField->paletteFadeActive = 1;
}

static inline int Alpha(int color)
{
    return color >> 24 & 0xFF;
}

void BgField_UpdatePaletteFade(BgField *bgField)
{
    int i, j, k;
    int from, to;
    if (!bgField->paletteFadeActive)
        return;
    if (bgField->paletteTime >= bgField->paletteDuration) {
        bgField->paletteFadeActive = 0;
        return;
    }
    from = bgField->paletteFrom;
    to = bgField->paletteTo;
    bgField->paletteTime++;
    for (i = 0; i < 5; i++) {
        BgFieldModel *model = &((BgFieldModel *)bgField->models)[i];
        if (model && ((int)model->flags) & BG_MODEL_SHOWN) {
            ModelData *group = (ModelData *)model->model.data;
            TexRef *slots = ((TexRef *)model->model.textures);
            if (slots) {
                for (j = 0; j < group->textureCount; j++) {
                    Texture *texture = TexRef_GetTexture(&slots[j]);
                    if (texture && texture->paletteCount) {
                        Rgba *color = (Rgba *)(((Palette *)texture->palette)->colors);
                        for (k = 0; k < ((Palette *)texture->palette)->count; k++) {
                            color[k].a = (int)((float)(unsigned int)Alpha(from) + (float)(Alpha(to) - Alpha(from)) /
                                                                                      (float)bgField->paletteDuration *
                                                                                      (float)bgField->paletteTime) &
                                         0xFF;
                        }
                    }
                }
            }
        }
    }
}

void BgField_HideModel(BgField *bgField, int index)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    if (model && (model->flags & BG_MODEL_SHOWN)) {
        model->flags &= ~BG_MODEL_SHOWN;
        model->flags |= BG_MODEL_HIDDEN;
    }
}

void BgField_ShowModel(BgField *bgField, int index)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    if (model && (model->flags & BG_MODEL_HIDDEN)) {
        model->flags &= ~BG_MODEL_HIDDEN;
        model->flags |= BG_MODEL_SHOWN;
    }
}

void BgField_ChangeModelTexAnim(BgField *bgField, int index, UAddr texAnimId)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    unsigned char path[256];

    if (model && (model->flags & BG_MODEL_SHOWN)) {
        memset(path, 0, 0xFF);
        sprintf((char *)path, "field_new/%03d/%s", bgField->id, texAnimId);
        UvAnimData_Release((UvAnimData *)model->uvAnim);
        UvAnimData_LoadAtHeapEnd((UvAnimData *)model->uvAnim, (char *)path);
        Model_SetUvAnim(&model->model, (int *)model->uvAnim);
    }
}

void BgField_UpdatePartCollisions(Addr bgField)
{
    int count = ((BgField *)bgField)->modelCount;
    for (int index = 0; index < count; index++) {
        PartCollision *entry = &((BgField *)bgField)->partCollisions[index];
        if (entry->data && entry->owner) {
            if (entry->owner->flags & BG_PART_REMOVED)
                Collision_SetEnabled((Collision *)entry->collision, 0);
            else
                Collision_SetEnabled((Collision *)entry->collision, 1);
            count = ((BgField *)bgField)->modelCount;
        }
    }
}

void BgField_SetModelsColor(BgField *bgField, int color)
{
    int index;

    if (bgField->models) {
        for (index = 0; index < 5; index++) {
            BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
            if (model->flags & BG_MODEL_SHOWN) {
                model->model.color = color;
                model->model.flags |= MODEL_COLOR_SET;
            }
        }
    }
}

void BgField_StartDarken(BgField *bgField, int duration)
{
    BgFieldModel *models = (BgFieldModel *)bgField->models;
    if (models) {
        if (duration == 0) {
            BgField_SetModelsColor(bgField, 0xFF282828);
            return;
        }
        bgField->colorTime = 0;
        bgField->colorDuration = duration;
        {
            Model *model = &models->model;
            bgField->colorFrom = model->color;
        }
        bgField->colorTo = 0xFF282828;
    }
}

void BgField_StartBrighten(BgField *bgField, int duration)
{
    BgFieldModel *models = (BgFieldModel *)bgField->models;
    if (models) {
        if (duration == 0) {
            BgField_SetModelsColor(bgField, models->color);
            return;
        }
        bgField->colorTime = 0;
        bgField->colorDuration = duration;
        {
            Model *model = &models->model;
            bgField->colorFrom = model->color;
        }
        bgField->colorTo = models->color;
    }
}

void BgField_SpawnGroundEffect(BgField *bgField)
{
    if (FieldEffect_FindById(0x22C300B))
        return;
    FieldEffect_Spawn(0x22C300B);
}

void BgField_DeleteGroundEffect(BgField *bgField)
{
    Effect *effect = FieldEffect_FindById(0x22C300B);
    if (!effect)
        return;
    Effect_RequestEnd(effect);
}

void BgField_DrawFrontModels(BgField *bgField)
{
    REF(BgFieldModel) *it = (REF(BgFieldModel) *)bgField->frontModels;
    REF(BgFieldModel) *end = (REF(BgFieldModel) *)bgField->frontModelsEnd;
    while (it != end) {
        REF(BgFieldModel) *next = it + 1;
        if (!((*it)->flags & BG_MODEL_SHOWN) || (*it)->flags & BG_MODEL_HIDDEN) {
            it = next;
            continue;
        }
        PaletteAnim_Apply(&(*it)->paletteAnim);
        Model_DrawLists(&(*it)->model);
        PaletteAnim_Restore(&(*it)->paletteAnim);
        it = next;
    }
}

void BgField_UpdateDungeonModels(BgField *bgField)
{
    int i;
    if (g_GameState.pauseMode)
        return;
    FieldAsset_UpdatePropColors();
    if (bgField->map) {
        int count = DesignData_GetModelCount((DesignData *)bgField->map->design);
        REF(FieldModel) *models = (REF(FieldModel) *)bgField->map->models;
        int j;
        for (j = 0; j < count; j++) {
            FieldModel *model = models[j];
            if (model && model->models && (model->models->model.flags & MODEL_TEXTURES_CHANGE))
                PaletteAnim_Update(&model->paletteAnim);
        }
    }
    for (i = 0; i < 5; i++) {
        if (!(bgField->models[i].flags & BG_MODEL_SHOWN) || (bgField->models[i].flags & BG_MODEL_HIDDEN))
            continue;
        if (bgField->models[i].fadeActive) {
            float alpha;
            bgField->models[i].fadeTime++;
            if (bgField->models[i].fadeTime < bgField->models[i].fadeDuration)
                alpha = bgField->models[i].fadeFrom + (bgField->models[i].fadeTo - bgField->models[i].fadeFrom) /
                                                          bgField->models[i].fadeDuration * bgField->models[i].fadeTime;
            else
                alpha = bgField->models[i].fadeTo;
            {
                Model *model = &bgField->models[i].model;
                model->flags |= MODEL_ALPHA_SET;
                model->alpha = alpha * 255.0f;
            }
        }
        Model_Update(&bgField->models[i].model);
    }
    if (!g_GameState.pauseMode)
        bgField->dungeonAnimTime += bgField->dungeonAnimStep;
}

void BgField_AddAreaShapes(BgField *bgField)
{
    int count = DesignData_GetMarkerCount((DesignData *)bgField->design);
    int i;
    for (i = 0; i < count; i++) {
        DesignMarker *marker = DesignData_GetMarker((DesignData *)bgField->design, i);
        if (marker->flags & 0x840)
            continue;
        if ((short)(marker->id & 0xFFFF) == -1)
            continue;
        AreaShape_Add(marker);
    }
}

void BgField_UpdateModels(BgField *bgField)
{
    int index;

    for (index = 0; index < 5; index++) {
        if ((((BgFieldModel *)bgField->models)[index].flags & BG_MODEL_SHOWN) &&
            !(((BgFieldModel *)bgField->models)[index].flags & BG_MODEL_HIDDEN)) {
            PaletteAnim_Update(&((BgFieldModel *)bgField->models)[index].paletteAnim);
            Model_Update(&((BgFieldModel *)bgField->models)[index].model);
        }
    }
}

void BgField_DrawModels(BgField *bgField)
{
    REF(BgFieldModel) * it;
    REF(BgFieldModel) * end;
    BgField_ApplyFog(bgField);
    it = (REF(BgFieldModel) *)bgField->mainModels;
    end = (REF(BgFieldModel) *)bgField->mainModelsEnd;
    while (it != end) {
        REF(BgFieldModel) *next = it + 1;
        if (!((*it)->flags & BG_MODEL_SHOWN) || (*it)->flags & BG_MODEL_HIDDEN) {
            it = next;
            continue;
        }
        PaletteAnim_Apply(&(*it)->paletteAnim);
        Model_Draw(&(*it)->model);
        PaletteAnim_Restore(&(*it)->paletteAnim);
        it = next;
    }
}

Addr BgField_PartsBegin(BgField *bgField)
{
    if (((bgField->partListEnd - bgField->partList) / 0x30) != 0) {
        return bgField->partList;
    }
    return 0;
}

Addr BgField_PartsEnd(BgField *bgField)
{
    int end = bgField->partListEnd;
    if (((end - bgField->partList) / 0x30) != 0) {
        return end;
    }
    return 0;
}

Addr BgField_AnimPartsBegin(BgField *bgField)
{
    if (((bgField->animPartListEnd - bgField->animPartList) / 0x260) != 0) {
        return bgField->animPartList;
    }
    return 0;
}

Addr BgField_AnimPartsEnd(BgField *bgField)
{
    int end = bgField->animPartListEnd;
    if (((end - bgField->animPartList) / 0x260) != 0) {
        return end;
    }
    return 0;
}

void BgField_ReserveParts(Addr bgField)
{
    BgPartList_Reserve((BgPartList *)&((BgField *)bgField)->partList, 0x80);
    BgAnimPartList_Reserve((BgAnimPartList *)&((BgField *)bgField)->animPartList, 0x20);
}

struct TagA {};

struct TagB {};

struct TagC {};

template <class T> inline T *Cpy2(T *f, T *l, T *o, const TagA &, const TagB &)
{
    for (int n = l - f; n > 0; --n) {
        *o = *f;
        ++f;
        ++o;
    }
    return o;
}

inline void Des(BgPartEntry *)
{
}

inline void Des(BgAnimPartEntry *p)
{
    if (p) {
        Model_Unload(&p->modelData);
        Model_Dtor(&p->modelData, 2);
    }
}

template <class T> inline void Des2(T *f, T *l, const TagC &)
{
    for (; f != l; ++f)
        Des(f);
}

template <class T> struct Vec {
    REF(T) s;
    REF(T) f;
    REF(T) e;

    unsigned int size() const { return f - s; }

    T *erase(T *a, T *b)
    {
        T *i = Cpy2(b, (T *)f, a, TagA(), TagB());
        Des2(i, f, TagC());
        f = i;
        return a;
    }

    void clear()
    {
        T *l = f;
        T *i = Cpy2(l, l, (T *)s, TagA(), TagB());
        T *z = f;
        Des2(i, z, TagC());
        f = i;
    }
};

struct BgFieldView {
    char p[0x150];
    Vec<BgPartEntry> v1;
    Vec<BgAnimPartEntry> v2;
};

void BgField_ClearParts(BgFieldView *bgField)
{
    if (bgField->v1.size())
        bgField->v1.clear();
    if (bgField->v2.size()) {
        BgAnimPartEntry *it = (BgAnimPartEntry *)BgField_AnimPartsBegin((BgField *)bgField);
        BgAnimPartEntry *end = (BgAnimPartEntry *)BgField_AnimPartsEnd((BgField *)bgField);
        for (; it != end; ++it)
            Model_Unload(&it->modelData);
        bgField->v2.clear();
    }
}

int BgField_HasPart(BgField *bgField, void *part)
{
    if (((BgPartEntry *)AS_POINTER(bgField->partListEnd)) - ((BgPartEntry *)AS_POINTER(bgField->partList))) {
        BgPartEntry *end;
        for (BgPartEntry *it = (BgPartEntry *)BgField_PartsBegin(bgField),
                         *x = (end = (BgPartEntry *)BgField_PartsEnd(bgField), (BgPartEntry *)0);
            it != end; it++) {
            if (it && it->index == ((BgPartEntry *)part)->index)
                return 1;
        }
    }
    return 0;
}

unsigned int BgField_HasAnimPart(Addr bgField, Addr part)
{
    if ((((BgField *)bgField)->animPartListEnd - ((BgField *)bgField)->animPartList) / 0x260 != 0) {
        BgAnimPartEntry *it = (BgAnimPartEntry *)BgField_AnimPartsBegin((BgField *)bgField);
        BgAnimPartEntry *end = (BgAnimPartEntry *)BgField_AnimPartsEnd((BgField *)bgField);
        for (; it != end; it++) {
            if (it && it->index == ((BgAnimPartEntry *)part)->index)
                return 1;
        }
    }
    return 0;
}

Addr BgField_GetModels(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->models);
}

static inline void Call(void (*callback)(void), int arg)
{
    int *cmd = (int *)*g_RenderQueue;
    cmd[0] = QUEUE_CALLBACK;
    cmd[1] = (Addr)callback;
    cmd[2] = arg;
    *g_RenderQueue += 0xC;
    *(int *)*g_RenderQueue = 0;
}

static inline void SetPos(TexColorVertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

static inline void SetUv(TexColorVertex *vertex, float a, float b)
{
    vertex->v = b;
    vertex->u = a;
}

static inline void Bar(float y0, float y1, int topColor, int bottomColor)
{
    TexColorVertex *vertex = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * 4);
    SetPos(&vertex[0], 0.0f, y0, 0.0f);
    SetPos(&vertex[1], 480.0f, y0, 0.0f);
    SetPos(&vertex[2], 0.0f, y1, 0.0f);
    SetPos(&vertex[3], 480.0f, y1, 0.0f);
    vertex[0].color = topColor;
    vertex[1].color = topColor;
    vertex[2].color = bottomColor;
    vertex[3].color = bottomColor;
    SetUv(&vertex[0], 0.0f, 0.0f);
    SetUv(&vertex[1], 0.0f, 0.0f);
    SetUv(&vertex[2], 0.0f, 0.0f);
    SetUv(&vertex[3], 0.0f, 0.0f);
    sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED_SCREEN, 4, 0, vertex);
}

static inline int On(FieldModel *entry)
{
    return entry && entry->models && (entry->models->model.flags & MODEL_TEXTURES_CHANGE);
}

void BgField_DrawDungeon(BgField *bgField)
{
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
    BgField_ApplyFog(bgField);
    if (BgField_IsDrawStep()) {
        REF(BgFieldModel) *it = (REF(BgFieldModel) *)bgField->mainModels;
        REF(BgFieldModel) *end = (REF(BgFieldModel) *)bgField->mainModelsEnd;
        int flags = 0;
        ModelData *data = 0;
        BgFieldModel *bgModel = 0;
        Model *model = 0;
        while (it != end) {
            REF(BgFieldModel) * next;
            bgModel = *it;
            next = it + 1;
            flags = bgModel->flags;
            if (!(flags & BG_MODEL_SHOWN) || (flags & BG_MODEL_HIDDEN)) {
                it = next;
                continue;
            }
            PaletteAnim_Apply(&bgModel->paletteAnim);
            bgModel = *it;
            model = &bgModel->model;
            data = (ModelData *)model->data;
            if (data) {
                if (data->flags & MODEL_DATA_HAS_DRAW_PACK)
                    Model_DrawSorted(model);
                else
                    Model_DrawLists(model);
                bgModel = *it;
            }
            PaletteAnim_Restore(&bgModel->paletteAnim);
            it = next;
        }
        if (bgField->map) {
            int count, i;
            REF(FieldModel) * models;
            FieldAsset_ApplyPropColors(bgField->map);
            count = DesignData_GetModelCount((DesignData *)bgField->map->design);
            models = (REF(FieldModel) *)bgField->map->models;
            for (i = 0; i < count; i++)
                if (On(models[i]))
                    PaletteAnim_Apply(&models[i]->paletteAnim);
            for (i = 0; i < count; i++)
                if (On(models[i]))
                    PaletteAnim_Restore(&models[i]->paletteAnim);
            FieldAsset_RestorePropColors();
        }
        if (Field_HasFlag(FIELD_SHADOWS_ON_TOP)) {
            RenderQueue_Select(RENDER_QUEUE_OVERLAY);
            Call(BgField_DrawBlobShadows, 0);
        } else
            ActorMgr_DrawBlobShadows();
        if (BgField_IsDrawStep())
            ScreenFx_DrawWave();
    }
    {
        int mode = *(int *)ScreenFx_GetBarModePtr();
        if (mode) {
            sceGuScissor(0, 0, 480, 272);
            if (mode != 5) {
                Addr status = (Addr)sceGuGetAllStatus();
                int w = -1;
                sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
                sceGuDisable(GU_DEPTH_TEST);
                sceGuDepthMask(1);
                sceGuDisable(GU_DITHER);
                sceGuDisable(GU_CULL_FACE);
                sceGuTexFilter(GU_NEAREST, GU_NEAREST);
                sceGuTexFunc(GU_MODULATE, GU_RGBA);
                sceGuShadeModel(1);
                sceGuTexWrap(GU_CLAMP, GU_CLAMP);
                sceGuEnable(GU_BLEND);
                sceGuSetStatus(GU_FRAGMENT_2X, 1);
                Bar(264.0f, 272.0f, 0xFF00, w);
                Bar(272.0f, 280.0f, w, 0xFF00);
                sceGuSetAllStatus((void *)status);
            }
        }
    }
}

void BgField_UpdateColorFade(BgField *bgField)
{
    if (bgField->colorDuration) {
        if (bgField->colorTime != bgField->colorDuration) {
            unsigned r = (int)((float)(unsigned)(bgField->colorFrom & 0xFF) +
                               (float)(int)((bgField->colorTo & 0xFF) - (bgField->colorFrom & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned g = (int)((float)(unsigned)((bgField->colorFrom >> 8) & 0xFF) +
                               (float)(int)(((bgField->colorTo >> 8) & 0xFF) - ((bgField->colorFrom >> 8) & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned b = (int)((float)(unsigned)((bgField->colorFrom >> 16) & 0xFF) +
                               (float)(int)(((bgField->colorTo >> 16) & 0xFF) - ((bgField->colorFrom >> 16) & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned a = (int)((float)(unsigned)((bgField->colorFrom >> 24) & 0xFF) +
                               (float)(int)(((bgField->colorTo >> 24) & 0xFF) - ((bgField->colorFrom >> 24) & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned color = (g << 8) | r;
            color |= a << 24;
            color |= b << 16;
            BgField_SetModelsColor(bgField, color);
        }
        bgField->colorTime = bgField->colorTime + 1;
        {
            int neg = bgField->colorDuration < 0;
            bgField->colorTime =
                neg ? 0 : (bgField->colorTime < bgField->colorDuration ? bgField->colorTime : bgField->colorDuration);
        }
    }
}

void BgField_StartPaletteAnim(
    BgField *bgField, int index, Addr texName, int row, int start, int backwards, int count, float speed)
{
    Addr texture = Model_FindTexture(((char *)&((BgFieldModel *)bgField->models)[index].model), texName);
    if (texture == 0)
        return;
    PaletteAnim_SetParams((&((BgFieldModel *)bgField->models)[index].paletteAnim), row, start, backwards, count, speed);
    PaletteAnim_SetTexture((&((BgFieldModel *)bgField->models)[index].paletteAnim), (Texture *)texture);
    Model_SetFlags((Model *)((char *)&((BgFieldModel *)bgField->models)[index].model), MODEL_TEXTURES_CHANGE);
}

#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void BgField_PlayModel(BgField *bgField, int index, bool paused)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    if (model == 0 || !(model->flags & BG_MODEL_SHOWN))
        return;
    if (((Addr)model->model.motion) != 0) {
        model->model.frame = MIN(Motion_GetLength((Motion *)((Addr)model->model.motion)), 0.0f);
        if (paused) {
            model->model.speedScale = 0.0f;
        } else {
            float one = 1.0f;
            model->model.speedScale = one;
        }
        Model_Update(&model->model);
    }
    model->model.motionPaused = paused & 0xFF;
}

void BgField_ChangeModelMotion(BgField *bgField, int index, Addr motionId)
{
    char path[256];
    struct BgFieldModel *model = &((struct BgFieldModel *)bgField->models)[index];
    if (model && (model->flags & BG_MODEL_SHOWN)) {
        memset(path, 0, 0xFF);
        sprintf(path, "field_new/%03d/%s", bgField->id, motionId);
        Motion_Release((Motion *)&model->motion);
        Motion_LoadAtHeapEnd((Motion *)&model->motion, path);
        model->motionId = 0;
        Model_AddMotion((Model *)((char *)&model->model), (Motion *)((char *)&model->motion));
        Model_PlayMotion((Model *)((char *)&model->model), 0, 0, 1, 0, 0.0f);
    }
}

void BgField_UpdatePartFades(BgField *bgField, Vec3WA *pos, float cellSize)
{
    Vec3WA delta;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && pos && bgField->map && bgField->map->design) {
        DungeonMapGrid *grid = ((DungeonMapGrid *)bgField->map->grid);
        int cellX = (int)((pos->x - grid->originX) / cellSize);
        float originZ = grid->originZ;
        int cellZ = (int)((pos->z - originZ) / cellSize);
        int width = grid->width;
        int height = grid->height;
        int radius = 8;
        int x0, x1, z0, z1;
        if (Field_HasFlag(FIELD_LONG_VIEW))
            radius = 16;
        int partCount = DesignData_GetPartCount((DesignData *)bgField->map->design);
        BgField_ClearPartFades(bgField);
        if (partCount >= 11) {
            x0 = cellX - radius;
            if (x0 < 0)
                x0 = 0;
            x1 = cellX + radius;
            if (x1 >= width)
                x1 = width;
            z0 = cellZ - radius;
            if (z0 < 0)
                z0 = 0;
            z1 = cellZ + radius;
            if (z1 >= height)
                z1 = height;
        } else {
            x0 = 0;
            width = 1;
            x1 = 1;
            z0 = 0;
            z1 = 1;
        }
        BlockCell *cells = ((BlockCell *)bgField->map->cells);
        DungeonPartEntry *ents = ((DungeonPartEntry *)bgField->map->entries);
        if (cells && ents) {
            int count = DesignData_GetPartCount((DesignData *)bgField->map->design);
            float zero = 0.0f;
            float dist = 15.0f;
            if (Field_HasFlag(FIELD_LONG_VIEW))
                dist = 30.0f;
            if (count < 11) {
                for (int i = 0; i < count; i++)
                    ents[i].alpha = 1.0f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * width + x;
                        BlockCell *cell = cells + at;
                        int num = cell->count;
                        for (int k = 0; k < num; k++) {
                            DungeonPartEntry *entry = &ents[cell->indices[k]];
                            entry->on = 1;
                            if (entry->part) {
                                Sub(t, entry->part->pos, *pos);
                                delta = t;
                                delta.y = zero;
                                float len = Vfpu_Fabsf(Length(delta));
                                if (dist <= len) {
                                    len -= dist;
                                    if (!(len < 5.0f)) {
                                        len = 1.0f - (len - 5.0f) / 5.0f;
                                        entry->alpha = len;
                                        if (len < zero)
                                            entry->alpha = zero;
                                    } else {
                                        entry->alpha = 1.0f;
                                    }
                                } else {
                                    entry->alpha = 1.0f;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

struct PartEntryInit {
    REF(FieldModel) model;
    int index, flags;
    float alpha, rotationY;
    int p14[3];
    Vec3WA position;

    PartEntryInit()
    {
        model = 0;
        index = -1;
        flags = 0;
        alpha = 0.0f;
        rotationY = 0.0f;
        Vec3WA z;
        z.z = z.y = z.x = 0.0f;
        position.x = z.x;
        position.y = z.y;
        position.z = z.z;
    }
};

struct AnimPartEntryInit : PartEntryInit {
    Model animModel;

    AnimPartEntryInit() { Model_Ctor(&animModel); }

    ~AnimPartEntryInit()
    {
        Model_Unload(&animModel);
        Model_Dtor(&animModel, 2);
    }
};

extern "C" {
void BgField_AddPart(BgField *, const PartEntryInit &);
void BgField_AddAnimPart(BgField *, const AnimPartEntryInit &);
}

FORCE_INLINE void DescribePart(
    REF(FieldModel) * p, DesignPart *partRef, DungeonPartEntry *entry, int id, PartEntryInit &part)
{
    part.model = *p;
    part.index = id;
    part.flags = partRef->flags;
    part.alpha = entry->alpha;
    part.rotationY = partRef->yaw;
    part.position = partRef->pos;
}

FORCE_INLINE void FadePart(DungeonPartEntry *ents, DungeonPartEntry *entry, int k, float dist, float zero, float len)
{
    if (!(len < dist)) {
        len -= dist;
        // Original bug: k counts the parts of the cell and is not an index of ents.
        if (!ents[k].instant) {
            len = 1.0f - (len - 5.0f) / 5.0f;
            entry->alpha = len;
            if (len < zero)
                entry->alpha = zero;
            else if (len > 1.0f)
                entry->alpha = 1.0f;
        } else {
            entry->alpha = 1.0f;
        }
    } else {
        entry->alpha = 1.0f;
    }
}

void BgField_CollectParts(BgField *bgField, Vec3WA *pos, float cellSize)
{
    Vec3WA delta;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && !(((int)bgField->flags) & BG_FIELD_HIDDEN) && bgField->map) {
        DungeonMapGrid *grid = ((DungeonMapGrid *)bgField->map->grid);
        if (!grid)
            return;
        float originX = grid->originX, originZ = grid->originZ;
        int cellX = (int)((pos->x - originX) / cellSize);
        int cellZ = (int)((pos->z - originZ) / cellSize);
        int width = grid->width;
        int height = grid->height;
        int radius = 8;
        int x0, x1, z0, z1;
        int big = Field_HasFlag(FIELD_LONG_VIEW);
        void *design = bgField->map->design;
        if (big)
            radius = 16;
        if (DesignData_GetPartCount((DesignData *)design) >= 11) {
            x0 = cellX - radius;
            if (x0 < 0)
                x0 = 0;
            x1 = cellX + radius;
            if (x1 >= width)
                x1 = width;
            z0 = cellZ - radius;
            if (z0 < 0)
                z0 = 0;
            z1 = cellZ + radius;
            if (z1 >= height)
                z1 = height;
        } else {
            x0 = 0;
            width = 1;
            x1 = 1;
            z0 = 0;
            z1 = 1;
        }
        BlockCell *cells = ((BlockCell *)bgField->map->cells);
        DungeonPartEntry *ents = ((DungeonPartEntry *)bgField->map->entries);
        if (cells && ents) {
            float zero = 0.0f;
            float dist = 15.0f;
            int far1 = Field_HasFlag(FIELD_LONG_VIEW);
            DungeonMap *map = bgField->map;
            void *design = map->design;
            if (far1)
                dist = 30.0f;
            REF(FieldModel) *models = ((REF(FieldModel) *)map->models);
            int partCount = DesignData_GetPartCount((DesignData *)design);
            BgField_ClearParts((BgFieldView *)bgField);
            if (partCount < 11) {
                for (int i = 0; i < partCount; i++)
                    ents[i].alpha = 0.9f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * width + x;
                        BlockCell *cell = cells + at;
                        int num = cell->count;
                        for (int k = 0; k < num; k++) {
                            int id = cell->indices[k];
                            unsigned char one = 1;
                            DungeonPartEntry *entry = &ents[id];
                            entry->on = one;
                            DesignPart *partRef = entry->part;
                            if (partRef) {
                                REF(FieldModel) *p = &models[partRef->modelIndex];
                                Sub(t, partRef->pos, *pos);
                                delta = t;
                                delta.y = zero;
                                float len = Vfpu_Fabsf(Length(delta));
                                FadePart(ents, entry, k, dist, zero, len);
                                if (*p) {
                                    PartEntryInit part;
                                    if ((*p)->models) {
                                        DescribePart(p, partRef, entry, id, part);
                                        if (!((*p)->flags & FIELD_MODEL_ANIMATED_PARTS)) {
                                            if (entry->alpha != 0.0f)
                                                BgField_AddPart(bgField, part);
                                        } else {
                                            if (entry->alpha != 0.0f) {
                                                AnimPartEntryInit animPart;
                                                (PartEntryInit &)animPart = part;
                                                BgField_AddAnimPart(bgField, animPart);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
