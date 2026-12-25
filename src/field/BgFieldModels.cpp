#include "game/actor_funcs.h"
#include "game/area_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/bg_anim_part_list_funcs.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/bg_field_globals.h"
#include "game/bg_field_model.h"
#include "game/bg_part_list_funcs.h"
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

struct G {
    char p[0x330];
    Vec3 pos;
    char q[0x3BC - 0x33C];
    int kind;
};

void BgField_DrawFadedParts(int arg0)
{
    V pos(0.0f, 0.0f, 0.0f);
    A *actor = (A *)Actor_FindByKind(((G *)g_Camera)->kind);
    if (actor)
        pos = actor->pos;
    else
        pos = V(((G *)g_Camera)->pos);
    if (BgField_IsDrawStep())
        BgField_DrawCurrentFaded((int)&pos);
}

void BgField_DrawAnimatedParts(int arg0)
{
    V pos(0.0f, 0.0f, 0.0f);
    A *actor = (A *)Actor_FindByKind(((G *)g_Camera)->kind);
    if (actor)
        pos = actor->pos;
    else
        pos = V(((G *)g_Camera)->pos);
    if (BgField_IsDrawStep())
        BgField_DrawCurrentAnimated((int)&pos);
}

struct E {
    int state;
    char on;
    unsigned char instant;
    char b[2];
    float alpha;
    char c[0x1C - 0xC];
};

void BgField_ClearPartFades(BgField *bgField)
{
    struct DungeonMap *map;
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (!(map = (DungeonMap *)bgField->map))
        return;
    {
        struct E *entries = (E *)map->entries;
        int i, count = DesignData_GetPartCount((DesignData *)map->design);
        for (i = 0; i < count; i++) {
            entries[i].state = 0;
            entries[i].instant = 0;
            entries[i].alpha = 0.0f;
        }
    }
}

struct Slot {
    int state;
    char a;
    char b;
    char pad0[0x12];
    int id;
};

void BgField_InitParts(BgField *bgField)
{
    if (((DungeonMap *)bgField->map)) {
        int count = DesignData_GetPartCount((DesignData *)(((DungeonMap *)bgField->map)->design));
        Slot *slot = ((Slot *)((DungeonMap *)bgField->map)->entries);
        for (int i = 0; i < count; i++) {
            slot[i].id = (int)DesignData_GetPart((DesignData *)(((DungeonMap *)bgField->map)->design), i);
            slot[i].state = 0;
            slot[i].a = 0;
            slot[i].b = 0;
        }
    }
}

struct ModelView : Model {
    void setPos(const float *p)
    {
        if (p) {
            position.x = p[0];
            position.y = p[1];
            position.z = p[2];
        }
    }

    void setRotY(float r) { rotation.y = r; }
};

struct Holder {
    ModelView *mdl;
};

static inline unsigned int MakeColor(unsigned char a)
{
    return ((unsigned int)a << 24) | 0x9B9B9B;
}

void BgField_DrawOpaquePartList(BgField *bgField, void *arg1)
{
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & 2)
        return;
    if (!bgField->map)
        return;
    int status = (int)sceGuGetAllStatus();
    sceGuBlendFunc(0, 2, 10, 0, -1);
    sceGuSetStatus(5, 0);
    sceGuSetStatus(1, 1);
    sceGuSetStatus(9, 1);
    sceGuSetStatus(7, 0);
    sceGuDepthMask(1);
    sceGuTexFilter(1, 1);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuSetStatus(0x15, 1);
    ModelClip_UpdatePlanes();
    BgPartEntry *it = (BgPartEntry *)BgField_PartsBegin(bgField);
    BgPartEntry *end = (BgPartEntry *)BgField_PartsEnd(bgField);
    while (it != end) {
        if (it) {
            Holder *holder = ((Holder *)it->model);
            if (holder) {
                if ((it->flags & 0x2000) || (it->flags & 0x10000)) {
                    it++;
                    continue;
                }
                holder->mdl->setPos(&it->position.x);
                holder->mdl->setRotY(it->rotationY);
                if (it->alpha < 1.0f) {
                    it++;
                    continue;
                }
                sceGuAmbient((int *)MakeColor((unsigned char)(it->alpha * 255.0f)));
                Model_DrawLists(holder->mdl);
            }
        }
        it++;
    }
    sceGuSetAllStatus((void *)status);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuDepthMask(0);
}

void BgField_DrawFadedPartList(BgField *bgField, int arg1, float arg2)
{
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & 2)
        return;
    if (!bgField->map)
        return;
    int status = (int)sceGuGetAllStatus();
    sceGuBlendFunc(0, 2, 10, 0, -1);
    sceGuSetStatus(5, 0);
    sceGuSetStatus(1, 1);
    sceGuSetStatus(9, 1);
    sceGuSetStatus(7, 0);
    sceGuDepthMask(1);
    sceGuTexFilter(1, 1);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuSetStatus(0x15, 1);
    ModelClip_UpdatePlanes();
    BgPartEntry *it = (BgPartEntry *)BgField_PartsBegin(bgField);
    BgPartEntry *end = (BgPartEntry *)BgField_PartsEnd(bgField);
    while (it != end) {
        if (it) {
            Holder *holder = ((Holder *)it->model);
            if (holder) {
                if ((it->flags & 0x2000) || (it->flags & 0x10000)) {
                    it++;
                    continue;
                }
                holder->mdl->setPos(&it->position.x);
                holder->mdl->setRotY(it->rotationY);
                if (it->alpha == 1.0f) {
                    it++;
                    continue;
                }
                sceGuAmbient((int *)MakeColor((unsigned char)(it->alpha * 255.0f)));
                Model_DrawLists(holder->mdl);
            }
        }
        it++;
    }
    sceGuSetAllStatus((void *)status);
    sceGuDepthMask(0);
}

typedef struct Res {
    int *data;
} Res;

typedef struct Mdl {
    unsigned int flags;
    int loaded;
    char pad[0x10 - 8];
    Vec3 pos;
    char pad1C[8];
    float scale;
} Mdl;

typedef struct Ent {
    Res *res;
    char pad4[8];
    float alpha;
    float size;
    char pad14[0xC];
    Vec3 pos;
    char pad2C[4];
    Mdl mdl;
    char pad58[0x174 - 0x58];
    unsigned char alpha8;
    char pad175[0x260 - 0x175];
} Ent;

void BgField_DrawAnimatedPartList(BgField *bgField, int arg1, float arg2)
{
    Ent *entry;
    Ent *end;
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & 2)
        return;
    if (!bgField->map)
        return;
    entry = (Ent *)BgField_AnimPartsBegin(bgField);
    end = (Ent *)BgField_AnimPartsEnd(bgField);
    for (; entry != end; entry++) {
        if (entry) {
            Res *res = entry->res;
            if (res) {
                Mdl *model = &entry->mdl;
                Vec3 *pos = &entry->pos;
                if (!entry->mdl.loaded) {
                    Model_InitFrom((Model *)model, (Model *)res->data, *res->data, 0);
                    Model_CopyAnims((Model *)model, (Model *)res->data);
                }
                if (pos) {
                    entry->mdl.pos.x = pos->x;
                    entry->mdl.pos.y = pos->y;
                    entry->mdl.pos.z = pos->z;
                }
                entry->mdl.scale = entry->size;
                Model_SetScale((Model *)model, 0.1f);
                entry->alpha8 = (int)(entry->alpha * 255.0f);
                entry->mdl.flags |= 0x40;
                Model_BuildYawMatrix(model, entry->size);
                Model_DrawLists((Model *)model);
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
    int r1 = Field_HasFlag(0x8000);
    if (r1 != 0) {
        return;
    }
    BgField_DrawFadedParts(0);
}

struct BE {
    int v;
    char pad[0x6BC];
};

void BgField_SetModelFlags(BgField *bgField, int index, int flags)
{
    if (((struct BE *)bgField->models))
        ((struct BE *)bgField->models)[index].v = flags;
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
        entry->model.flags |= 0x40;
    }
}

void BgField_SetShapeVisible(int bgField, int index, unsigned int name, unsigned char visible)
{
    unsigned int *model;

    model = (unsigned int *)(*(int *)(bgField + 8) + index * 0x6c0);
    if ((model != (unsigned int *)0x0) && ((*model & 1) != 0)) {
        Model_ShowMesh((Model *)(int)(model + 4), (const char *)name, visible);
    }
}

void BgField_SetModelScroll(float speed, int bgField, int index)
{
    unsigned int *model;
    unsigned int *p0;
    model = (unsigned int *)((*((int *)(bgField + 8))) + (index * 0x6c0));
    if ((model != (unsigned int *)0x0) && ((p0, ((*model) & 1) != 0))) {
        Model_SetUvAnimSpeed((Model *)(model + 4), speed);
        Model_SetColorAnimSpeed((Model *)(model + 4), speed);
        Model_SetMaterialAnimSpeed((Model *)(model + 4), speed);
    }
}

int BgField_GetModel(void *bgField, int index)
{
    if (index < 5) {
        return (*(int *)((char *)bgField + 8)) + (index * 0x6C0) + 0x10;
    }
    return 0;
}

int BgField_IsDungeon(BgField *bgField)
{
    return Area_IsDungeon((int)((void *)bgField->id));
}

static inline void SetLoop(BgFieldModel *model, unsigned char v)
{
    model->model.motionPaused = v;
}

static inline void SetPos(BgFieldModel *model, float v)
{
    model->model.speedScale = v;
}

void BgField_PlayAllModels(BgField *bgField, bool back)
{
    int i;
    BgFieldModel *model = 0;
    for (i = 0; i < 5; i++) {
        model = &((BgFieldModel *)bgField->models)[i];
        if (!model)
            continue;
        if (!(model->flags & 1))
            continue;
        if (model->model.motion) {
            model->model.frame = Motion_GetLength((Motion *)model->model.motion) <= 0.0f
                                     ? Motion_GetLength((Motion *)model->model.motion)
                                     : 0.0f;
            if (back)
                SetPos(model, 0.0f);
            else
                SetPos(model, 1.0f);
            Model_Update(&model->model);
        }
        SetLoop(model, back);
    }
}

struct Unit {
    unsigned int flags;
    char pad0[0x151];
    bool visible;
    char pad1[0x6C0 - 0x156];

    bool Active() const { return flags & 1; }

    void SetVisible(int v) { visible = v; }
};

void BgField_SetModelsVisible(BgField *bgField, bool visible)
{
    for (int i = 0; i < 5; i++) {
        Unit *unit = &((Unit *)bgField->models)[i];
        if (unit && unit->Active())
            unit->SetVisible(visible);
    }
}

void BgField_SetModelFlag145(int bgField, int index, unsigned char value)
{
    unsigned int *model;

    model = (unsigned int *)(*(int *)(bgField + 8) + index * 0x6c0);
    if ((model != (unsigned int *)0x0) && ((*model & 1) != 0)) {
        *(unsigned char *)((int)model + 0x155) = value != '\0';
    }
}

void BgField_SetModelFrame(BgField *bgField, int index, int frame)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    if (model != 0 && (model->flags & 1)) {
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
        if (model && (model->flags & 1)) {
            ModelData *data = (ModelData *)model->model.data;
            int x = (int)model->model.textures;
            if (data == 0 || x == 0)
                continue;
            PaletteList_CopyFromTextures((PaletteList *)&bgField->palettes[i], (void *)x, data->textureCount, 0);
        }
    }
    bgField->paletteFrom = from;
    bgField->paletteTo = to;
    bgField->paletteDuration = duration;
    bgField->paletteFadeActive = 1;
}

typedef struct Group {
    int f00, f04, count;
} Group;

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
        if (model && ((int)model->flags) & 1) {
            Group *group = ((Group *)model->model.data);
            TexRef *slots = ((TexRef *)model->model.textures);
            if (slots) {
                for (j = 0; j < group->count; j++) {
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
    if (model && (model->flags & 1)) {
        model->flags &= ~1;
        model->flags |= 0x20;
    }
}

void BgField_ShowModel(BgField *bgField, int index)
{
    int param_1 = (int)bgField;
    unsigned int *model;
    unsigned int flags;
    model = (unsigned int *)((*((int *)(param_1 + 8))) + (index * 0x6c0));
    if ((model != (unsigned int *)0x0) && (((*model) & 0x20) != 0)) {
        flags = (*model) & 0xffffffdf;
        *model = flags;
        *model = flags;
        *model = (*model) | 1;
    }
}

void BgField_ChangeModelTexAnim(BgField *bgField, int index, unsigned int texAnimId)
{
    unsigned int *uvAnim;
    unsigned int *model;
    unsigned char path[256];

    model = (unsigned int *)(((unsigned int *)bgField)[2] + index * 0x6c0);
    if ((model != (unsigned int *)0x0) && ((*model & 1) != 0)) {
        memset(path, 0, 0xff);
        sprintf((char *)path, D_08A1FFE4, *((unsigned int *)bgField), texAnimId);
        uvAnim = model + 0x90;
        UvAnimData_Release((UvAnimData *)uvAnim);
        UvAnimData_LoadFileMode4((UvAnimData *)uvAnim, (char *)path);
        Model_SetUvAnim((Model *)(model + 4), (int *)uvAnim);
    }
}

void BgField_UpdatePartCollisions(int bgField)
{
    int count;
    int *entry;
    int offset;
    int index;
    count = *((int *)(bgField + 0x1a0));
    index = 0;
    offset = 0;
    if (index < count) {
        do {
            entry = (int *)((*((int *)(bgField + 0x10))) + offset);
            if ((entry[1] != 0) && ((*entry) != 0)) {
                if (!(((*((unsigned int *)((*entry) + 0xec))) & 0x10000) == 0)) {
                    Collision_SetEnabled((Collision *)entry[2], 0);
                    count = *((int *)(bgField + 0x1a0));
                } else {
                    Collision_SetEnabled((Collision *)entry[2], 1);
                    count = *((int *)(bgField + 0x1a0));
                }
            }
            index += 1;
            offset = offset + 0xc;
        } while (index < count);
    }
}

void BgField_SetModelsColor(BgField *bgField, int color)
{
    int offset;
    int index;
    void *model;

    index = 0;
    if ((*(int *)((char *)bgField + 8)) != 0) {
        offset = 0;
        do {
            model = (void *)((*(int *)((char *)bgField + 8)) + offset);
            if ((*(int *)((char *)model + 0)) & 1) {
                (*(int *)((char *)model + 0x1F0)) = color;
                (*(int *)((char *)model + 0x10)) = (int)((*(int *)((char *)model + 0x10)) | 0x80);
            }
            index += 1;
            offset += 0x6C0;
        } while (index < 5);
    }
}

typedef struct Key {
    char p[0x1E0];
    int v;
    char q[0x6A4 - 0x1E4];
} Key;

typedef struct Own {
    char p[0x10];
    Key k[1];
} Own;

void BgField_StartDarken(BgField *bgField, int duration)
{
    Own *models = (Own *)bgField->models;
    if (models) {
        if (duration == 0) {
            BgField_SetModelsColor(bgField, 0xFF282828);
            return;
        }
        bgField->colorTime = 0;
        bgField->colorDuration = duration;
        {
            Key *key = models->k;
            bgField->colorFrom = key->v;
        }
        bgField->colorTo = 0xFF282828;
    }
}

typedef struct Own6 {
    char p[0x6B4];
    int last;
} Own6;

void BgField_StartBrighten(BgField *bgField, int duration)
{
    Own *models = (Own *)bgField->models;
    if (models) {
        if (duration == 0) {
            BgField_SetModelsColor(bgField, ((Own6 *)models)->last);
            return;
        }
        bgField->colorTime = 0;
        bgField->colorDuration = duration;
        {
            Key *key = models->k;
            bgField->colorFrom = key->v;
        }
        bgField->colorTo = ((Own6 *)models)->last;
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
    BgFieldModel **it = (BgFieldModel **)bgField->frontModels;
    BgFieldModel **end = (BgFieldModel **)bgField->frontModelsEnd;
    while (it != end) {
        BgFieldModel **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        PaletteAnim_Apply(&(*it)->paletteAnim);
        Model_DrawLists(&(*it)->model);
        PaletteAnim_Restore(&(*it)->paletteAnim);
        it = next;
    }
}

typedef struct Sub {
    unsigned int flags;
    char p4[0x144 - 4];
    unsigned char alpha;
} Sub;

typedef struct UpdateDungeonModelsE {
    unsigned int flags;
    char p4[0xC];
    Sub sub;
    char p[0x6A0 - 0x10 - sizeof(Sub)];
    int active;
    int max;
    int cnt;
    float a;
    float b;
    char p6B4[0x6C0 - 0x6B4];
} UpdateDungeonModelsE;

void BgField_UpdateDungeonModels(BgField *bgField)
{
    int i;
    if (g_GameState.pauseMode)
        return;
    FieldAsset_UpdatePropColors();
    if (((DungeonMap *)bgField->map)) {
        int count = DesignData_GetModelCount((DesignData *)(int)(((DungeonMap *)bgField->map)->design));
        FieldModel **models = (FieldModel **)(((DungeonMap *)bgField->map)->models);
        int j;
        for (j = 0; j < count; j++) {
            FieldModel *model = models[j];
            if (model && ((unsigned int *)model->models) && (*((unsigned int *)model->models) & 0x1000))
                PaletteAnim_Update(&model->paletteAnim);
        }
    }
    for (i = 0; i < 5; i++) {
        if (!(((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].flags & 1) ||
            (((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].flags & 0x20))
            continue;
        if (((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].active) {
            float alpha;
            ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].cnt++;
            if (((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].cnt <
                ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].max)
                alpha = ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].a +
                        (((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].b -
                            ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].a) /
                            ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].max *
                            ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].cnt;
            else
                alpha = ((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].b;
            {
                Sub *sub = &((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].sub;
                sub->flags |= 0x40;
                sub->alpha = alpha * 255.0f;
            }
        }
        Model_Update((Model *)(&((UpdateDungeonModelsE *)((unsigned int *)bgField->models))[i].sub));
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
    int *model;
    int flags;
    int offset;
    int index;

    index = 0;
    offset = 0;
    do {
        model = (int *)((*(int *)((char *)bgField + 8)) + offset);
        flags = *model;
        if ((flags & 1) && !(flags & 0x20)) {
            PaletteAnim_Update(&((BgFieldModel *)model)->paletteAnim);
            Model_Update((Model *)(void *)((*(int *)((char *)bgField + 8)) + offset + 0x10));
        }
        index += 1;
        offset += 0x6C0;
    } while (index < 5);
}

void BgField_DrawModels(BgField *bgField)
{
    BgFieldModel **it;
    BgFieldModel **end;
    BgField_ApplyFog(bgField);
    it = (BgFieldModel **)bgField->mainModels;
    end = (BgFieldModel **)bgField->mainModelsEnd;
    while (it != end) {
        BgFieldModel **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        PaletteAnim_Apply(&(*it)->paletteAnim);
        Model_Draw(&(*it)->model);
        PaletteAnim_Restore(&(*it)->paletteAnim);
        it = next;
    }
}

int BgField_PartsBegin(BgField *bgField)
{
    if (((bgField->partListEnd - bgField->partList) / 0x30) != 0) {
        return bgField->partList;
    }
    return 0;
}

int BgField_PartsEnd(BgField *bgField)
{
    int end;
    if (bgField) {
        end = *((int *)(((signed char *)bgField) + 0x154));
    } else {
        end = *((int *)(((signed char *)bgField) + 0x154));
    }
    if ((((int)(end - (*((int *)(((signed char *)bgField) + 0x150))))) / 48) == 0) {
        return 0;
    }
    return end;
}

int BgField_AnimPartsBegin(BgField *bgField)
{
    if (((bgField->animPartListEnd - bgField->animPartList) / 0x260) != 0) {
        return bgField->animPartList;
    }
    return 0;
}

int BgField_AnimPartsEnd(BgField *bgField)
{
    int new_var2[2];
    new_var2[1] = *((int *)(((signed char *)bgField) + 0x160));
    if ((((int)(new_var2[1] - (*((int *)(((signed char *)bgField) + 0x15C))))) / 608) == 0) {
        new_var2[0] = 0;
        return new_var2[0];
    }
    return new_var2[1];
}

void BgField_ReserveParts(int bgField)
{
    BgPartList_Reserve((BgPartList *)(bgField + 336), 0x80);
    BgAnimPartList_Reserve((BgAnimPartList *)(bgField + 348), 0x20);
}

struct E1 {
    int a, b, c;
    float d, e;
    int p14[3];
    Vec3WA pos;
};

struct P2 {
    int x, y;
};

struct E2 {
    P2 v[76];
};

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

inline void Des(E1 *)
{
}

inline void Des(E2 *p)
{
    if (p) {
        Model_Unload((Model *)&p->v[6]);
        Model_Dtor((Model *)&p->v[6], 2);
    }
}

template <class T> inline void Des2(T *f, T *l, const TagC &)
{
    for (; f != l; ++f)
        Des(f);
}

template <class T> struct Vec {
    T *s, *f, *e;

    unsigned int size() const { return f - s; }

    T *erase(T *a, T *b)
    {
        T *i = Cpy2(b, f, a, TagA(), TagB());
        Des2(i, f, TagC());
        f = i;
        return a;
    }

    void clear()
    {
        T *l = f;
        T *i = Cpy2(l, l, s, TagA(), TagB());
        T *z = f;
        Des2(i, z, TagC());
        f = i;
    }
};

struct BgFieldView {
    char p[0x150];
    Vec<E1> v1;
    Vec<E2> v2;
};

void BgField_ClearParts(BgFieldView *bgField)
{
    if (bgField->v1.size())
        bgField->v1.clear();
    if (bgField->v2.size()) {
        E2 *it = (E2 *)BgField_AnimPartsBegin((BgField *)bgField);
        E2 *end = (E2 *)BgField_AnimPartsEnd((BgField *)bgField);
        for (; it != end; ++it)
            Model_Unload((Model *)&it->v[6]);
        bgField->v2.clear();
    }
}

struct HasPartE {
    int a;
    int id;
    char pad[0x28];
};

int BgField_HasPart(BgField *bgField, void *part)
{
    if (((HasPartE *)bgField->partListEnd) - ((HasPartE *)bgField->partList)) {
        HasPartE *end;
        for (HasPartE *it = (HasPartE *)BgField_PartsBegin(bgField),
                      *x = (end = (HasPartE *)BgField_PartsEnd(bgField), (HasPartE *)0);
            it != end; it++) {
            if (it && it->id == ((HasPartE *)part)->id)
                return 1;
        }
    }
    return 0;
}

unsigned int BgField_HasAnimPart(int bgField, int part)
{
    int iVar1;
    int iVar2;

    if ((*(int *)(bgField + 0x160) - *(int *)(bgField + 0x15c)) / 0x260 != 0) {
        iVar1 = BgField_AnimPartsBegin((BgField *)bgField);
        iVar2 = BgField_AnimPartsEnd((BgField *)bgField);
        for (; iVar1 != iVar2; iVar1 = iVar1 + 0x260) {
            if ((iVar1 != 0) && (*(int *)(iVar1 + 4) == *(int *)(part + 4))) {
                return 1;
            }
        }
    }
    return 0;
}

int BgField_GetModels(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->models);
}

typedef struct Part {
    int f0;
    ModelData *mdl;
} Part;

typedef struct Act {
    int flags;
    char p4[0xC];
    Part part;
    char p18[0x268];
    char prof[4];
} Act;

typedef struct DrawDungeonEnt {
    int *info;
    char p4[0x6C];
    char prof[4];
} DrawDungeonEnt;

typedef struct CmdBuf {
    int *cur;
} CmdBuf;

static inline void Call(void (*callback)(void), int arg)
{
    int *cmd = ((CmdBuf *)g_RenderQueue)->cur;
    cmd[0] = 0x1B;
    cmd[1] = (int)callback;
    cmd[2] = arg;
    ((CmdBuf *)g_RenderQueue)->cur += 3;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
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
    sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
}

static inline int On(DrawDungeonEnt *entry)
{
    return entry && entry->info && (*entry->info & 0x1000);
}

void BgField_DrawDungeon(BgField *bgField)
{
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
    BgField_ApplyFog(bgField);
    if (BgField_IsDrawStep()) {
        Act **it = ((Act **)bgField->mainModels), **end = ((Act **)bgField->mainModelsEnd);
        int flags = 0;
        ModelData *data = 0;
        Act *actor = 0;
        Part *part = 0;
        while (it != end) {
            Act **next;
            actor = *it;
            next = it + 1;
            flags = actor->flags;
            if (!(flags & 1) || (flags & 0x20)) {
                it = next;
                continue;
            }
            PaletteAnim_Apply((PaletteAnim *)actor->prof);
            actor = *it;
            part = &actor->part;
            data = part->mdl;
            if (data) {
                if (data->flags & 1)
                    Model_DrawSorted((Model *)part);
                else
                    Model_DrawLists((Model *)part);
                actor = *it;
            }
            PaletteAnim_Restore((PaletteAnim *)actor->prof);
            it = next;
        }
        if (((DungeonMap *)bgField->map)) {
            int count, i;
            DrawDungeonEnt **models;
            FieldAsset_ApplyPropColors((DungeonMap *)bgField->map);
            count = DesignData_GetModelCount((DesignData *)(((DungeonMap *)bgField->map)->design));
            models = ((DrawDungeonEnt **)((DungeonMap *)bgField->map)->models);
            for (i = 0; i < count; i++)
                if (On(models[i]))
                    PaletteAnim_Apply((PaletteAnim *)models[i]->prof);
            for (i = 0; i < count; i++)
                if (On(models[i]))
                    PaletteAnim_Restore((PaletteAnim *)models[i]->prof);
            FieldAsset_RestorePropColors();
        }
        if (Field_HasFlag(0x200)) {
            RenderQueue_Select(1);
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
                int status = (int)sceGuGetAllStatus();
                int w = -1;
                sceGuBlendFunc(0, 2, 10, 0, -1);
                sceGuDisable(1);
                sceGuDepthMask(1);
                sceGuDisable(6);
                sceGuDisable(5);
                sceGuTexFilter(0, 0);
                sceGuTexFunc(0, 1);
                sceGuShadeModel(1);
                sceGuTexWrap(1, 1);
                sceGuEnable(4);
                sceGuSetStatus(0x15, 1);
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
