#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/unsized.h"
#include "game/chara_data_flags.h"
#include "game/asset_selection.h"
#include "game/dispatch.h"
#include "game/sg_entry_funcs.h"
#include "game/area_funcs.h"
#include "game/tex_ref.h"
#include "game/dungeon_icon.h"
#include "game/array_funcs.h"
#include "game/actor_kinds.h"
#include "game/actor.h"
#include "game/actor_callback_funcs.h"
#include "game/actor_effects.h"
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/actor_gauge.h"
#include "game/actor_globals.h"
#include "game/actor_params.h"
#include "game/actor_textures_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/battle_unit.h"
#include "game/cam_bank_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_anim_paks_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_data_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_globals.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/character_data.h"
#include "game/common_ui_funcs.h"
#include "game/d_list_funcs.h"
#include "game/enemy_atk_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/game_flags.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/look_at_npc_funcs.h"
#include "game/master_param_funcs.h"
#include "game/material_anim.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set.h"
#include "game/motion_set_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/rng.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/script.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/script_state.h"
#include "game/script_task_funcs.h"
#include "game/servant_atk_funcs.h"
#include "game/servant_param_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/shadow_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_pack_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern REF(char) g_ArrayHeaderSize;
int Actor_OnLoadedStub(Actor *);
extern char s_chr_cmn_proc_dat_2[UNSIZED], s_chr_cmn_base00_psp_Im_2[UNSIZED], s_chr_cmn_base01_psp_Im_2[UNSIZED],
    s_chr_s_0003_d_mob[UNSIZED], s_chr_s_0003_mob[UNSIZED], s_chr_s_0000_ex_dat_2[UNSIZED], s_chr_s_0000_dat_2[UNSIZED],
    s_chr_s_0004_d0_txb[UNSIZED], s_chr_s_0004_txb[UNSIZED], s_chr_s_0006_d0_txb[UNSIZED], s_chr_s_0006_txb[UNSIZED],
    s_death_arm_02d[UNSIZED], s_death_body_02d[UNSIZED], s_death_face_02d[UNSIZED], s_death_leg_02d[UNSIZED],
    s_death_arm[UNSIZED], s_death_body[UNSIZED], s_death_face[UNSIZED], s_death_leg[UNSIZED], s_heart_02d[UNSIZED],
    s_heart[UNSIZED], s_chr_s_cam_bnk[UNSIZED];
extern const char s_chr_s_0000_ex_dat[UNSIZED], s_chr_s_0000_dat[UNSIZED], s_chr_s_04d_1d_1d_psp_ex_Im[UNSIZED],
    s_chr_s_04d_1d_1d_psp_Im[UNSIZED], s_chr_s_04d_psp_Im[UNSIZED], s_chr_s_0002_d_ex_mob[UNSIZED],
    s_chr_s_0002_d_mob[UNSIZED], s_chr_s_0002_mob[UNSIZED], s_chr_s_0005_d_mob[UNSIZED], s_chr_s_0005_mob[UNSIZED],
    s_chr_s_obj_ex_dat[UNSIZED], s_chr_s_obj_dat[UNSIZED], s_chr_s_0004_tab[UNSIZED], s_shadowShape[UNSIZED],
    s_peafowl_bShape[UNSIZED], s_chr_s_0000_d_fcb[UNSIZED], s_chr_s_0000_fcb[UNSIZED], s_chr_s_0002_d_txb[UNSIZED],
    s_chr_s_0002_txb[UNSIZED], s_chr_s_0003_d_txb[UNSIZED], s_chr_s_0003_txb[UNSIZED], s_chr_s_0010_d_txb[UNSIZED],
    s_chr_s_0010_txb[UNSIZED], s_chr_s_0011_d_txb[UNSIZED], s_chr_s_0011_txb[UNSIZED];
}

typedef struct MaterialAnimRequest {
    int f0;
    int id;
} MaterialAnimRequest;

void Chara_SetMaterialAnimById(Actor *owner, Model *model, void *request)
{
    MaterialAnim *anim;
    UAddr mask;
    unsigned char loop;

    if (!owner || !model || !request)
        return;
    anim = CharaAnimPaks_Find(&owner->animPaks, ((MaterialAnimRequest *)request)->id);
    if (anim) {
        loop = model->loop != 0;
        mask = (UAddr)g_MaterialAnimEnabled;
        if (loop & 0xFF)
            MaterialAnim_ClearFlag(anim, mask);
        else
            MaterialAnim_SetFlag(anim, mask);
        Model_SetMaterialAnim(model, anim);
        model->materialTime = 0.0f;
    } else {
        Model_ClearMaterialAnim(model);
    }
}

void Chara_InitDataList(void)
{
    CharaData_InitList();
}

struct T;

void Chara_InitCommon(void)
{
    if (!g_CharaTask) {
        T *task = 0;
        T *memory = (T *)Mem_New(0x140);
        if (memory) {
            ScriptTask_Init((ScriptTask *)memory);
            task = memory;
        }
        g_CharaTask = task;
        ScriptTask_LoadFile((ScriptTask *)task, s_chr_cmn_proc_dat_2);
        Task_SetPriority((Task *)((T *)g_CharaTask), 5);
        Model_Load((unsigned int *)((char *)&g_CommonModelA), (UAddr)s_chr_cmn_base00_psp_Im_2, 0, 0);
        Model_Load((unsigned int *)((char *)&g_CommonModelB), (UAddr)s_chr_cmn_base01_psp_Im_2, 0, 0);
        DList_Init((DListNode *)&g_HiddenRequests);
    }
}

struct B {
    char pad[0x44];
    VTABLE
    VIRTUAL_DTOR(B);
};

struct C : B {
    int f48;
    int f4C;

    struct E {
        int f50;
        int r[11];
    } e[5];
};

void Chara_ReleaseCommon(void)
{
    if (g_CharaTask) {
        Model_Unload(&g_CommonModelB);
        Model_Unload(&g_CommonModelA);
        ActorMgr_ClearHiddenRequests();
        ActorMgr_ReleaseActors();
        ScriptTask_Release((ScriptTask *)((C *)g_CharaTask));
        delete ((C *)g_CharaTask);
        g_CharaTask = 0;
    }
    CharaData_FreeAll();
    ScriptContext_SetActor(0);
}

void Chara_SetTaskEnabled(unsigned char isEnabled)
{
    if (g_CharaTask)
        Task_SetEnabled((Task *)g_CharaTask, isEnabled);
}

void Chara_LoadMotion(Actor *actor)
{
    if (actor->settings->flags & ACTOR_SETTING_MOTION_PAK) {
        char path[128];
        memset(path, 0, sizeof(path));
        int variant = Actor_GetVariant(actor);
        int id = actor->id;
        char *name = g_CharaNames[CharaId_GetBase(id)];
        if (variant >= 0)
            sprintf(path, s_chr_s_0003_d_mob, name, variant);
        else
            sprintf(path, s_chr_s_0003_mob, name);
        CharacterData *entry = CharaData_Find(id);
        if (entry) {
            REF(void) motion = 0;
            CharaData_GetMotionPak(entry, 1, (int *)&motion, (Addr)path, 0, 0);
            MotionSet_SetPak(actor->motionSet, 1, (Addr)motion);
        }
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        CharacterData *entry = CharaData_Find(actor->id);
        if (entry && (entry->flags & CHARA_DATA_SOUND) && CharaId_LoadSoundBank(entry->id))
            entry->flags |= CHARA_DATA_SOUND_LOADED;
    }
    if (actor) {
        switch (actor->id) {
        case 34:
        case 39:
            Actor_SetHiShape(actor, 1);
            break;
        }
    }
}

struct Q {
    int a;
    int f4;
};

struct R {
    int a, b;
    REF(struct Q) f8;
};

void Chara_ReleaseMotion(Actor *actor)
{
    struct CharacterData *characterData;
    if (!actor)
        return;
    characterData = CharaData_Find(actor->id);
    if (characterData && (characterData->flags & CHARA_DATA_SOUND))
        CharaId_FreeSoundBank(characterData->id);
    {
        int *slot = &((struct R *)actor->motionSet)->f8->f4;
        MotionPak_Release((MotionPak *)AS_POINTER(*slot));
    }
    {
        int *slot = &((struct R *)actor->motionSet)->f8->f4;
        *slot = 0;
    }
}

void Chara_InitMp(Actor *actor)
{
    Chara_RecalcMaxMp(actor, 0);
    if (g_GameState.flags & GAME_DUNGEON)
        Chara_FillMp(actor, 1, 0);
    else
        Chara_FillMp(actor, 0, 0);
}

struct Mat {
    Vec4A x, y, z, w;
};

struct Eq {
    int texture, row, start, backwards, count;
    float speed;
};

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

inline void *operator new(NewSize size, int tag)
{
    return Heap3_NewTagged(size, tag);
}

struct ActorC : Actor {
    ActorC() { Actor_Ctor(this); }
};

inline Script *NewScripts(int count)
{
    Script *script = 0;
    int scriptCount = count;
    Addr memory = (Addr)Heap3_NewArrayTagged((Addr)(g_ArrayHeaderSize + 0x1C0), 1);
    if (memory)
        script = (Script *)func_0898854C((char *)(memory + (Addr)g_ArrayHeaderSize), scriptCount, 0xE0, Script_Init, 0);
    return script;
}

static inline void LoadCostumeTextures(int id, Actor *data, Actor *actor)
{
    if (actor->settings->flags & ACTOR_SETTING_COSTUME_TEXTURES) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0010_d_txb, Chara_GetName(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0010_txb, Chara_GetName(id));
        ActorTextures_Load(&actor->costumeTextures, buf);
        actor->costumeTextures.mode = 0;
    } else if (actor->settings->flags & ACTOR_SETTING_COSTUME_TEXTURES_ALT) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0011_d_txb, Chara_GetName(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0011_txb, Chara_GetName(id));
        ActorTextures_Load(&actor->costumeTextures, buf);
        actor->costumeTextures.mode = (void *)1;
    }
}

static inline void SetFloorScripts(Actor *actor)
{
    int floor = Area_GetFloor(g_GameState.area);
    {
        int *file = (int *)actor->script.base;
        if (!floor) {
            actor->floorScript = (Addr)file + file[11];
            file = (int *)actor->script.base;
        } else {
            actor->floorScript = (Addr)file + file[12];
            file = (int *)actor->script.base;
        }
        int aiOffset = file[13];
        actor->aiScript = (Addr)file + aiOffset;
    }
}

static inline void SelectAnkleForArea(Actor *actor, int scene)
{
    if (actor->id == 15) {
        if (scene == 0x1F)
            Actor_SelectAnkle(actor, 1);
        else
            Actor_SelectAnkle(actor, 0);
    } else if (Area_UsesSecondAnkle(scene))
        Actor_SelectAnkle(actor, 1);
    else
        Actor_SelectAnkle(actor, 0);
}

static inline void LoadMouthTextures(int id, Actor *data, Actor *actor)
{
    if (actor->settings->flags & ACTOR_SETTING_MOUTH_TEXTURES) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0003_d_txb, Chara_GetName(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0003_txb, Chara_GetName(id));
        ActorTextures_Load(&actor->mouthTextures, buf);
    }
}

static inline void HideWeapons(Actor *actor)
{
    Actor_ShowWeapon(actor, 0, 0);
    Actor_ShowWeapon(actor, 1, 0);
    Actor_ShowWeapon(actor, 2, 0);
    Actor_ShowWeapon(actor, 3, 0);
    Actor_ShowWeapon(actor, 4, 0);
    Actor_ShowWeapon(actor, 5, 0);
    Actor_ShowWeapon(actor, 6, 0);
}

static inline void BuildModelPath(char *path, Actor *data, Actor *actor, const char *name, int variant)
{
    if (data->scriptSlot >= 0) {
        if (actor->assetFlags & ACTOR_ASSET_EX_VERSION)
            sprintf(path, s_chr_s_04d_1d_1d_psp_ex_Im, name, variant, data->scriptSlot, 0);
        else
            sprintf(path, s_chr_s_04d_1d_1d_psp_Im, name, variant, data->scriptSlot, 0);
    } else
        sprintf(path, s_chr_s_04d_psp_Im, name, variant);
}

static inline void BuildMotionPath(char *path, Actor *data, Actor *actor, const char *name)
{
    if (data->scriptSlot >= 0) {
        if (actor->assetFlags & ACTOR_ASSET_EX_VERSION)
            sprintf(path, s_chr_s_0002_d_ex_mob, name, data->scriptSlot);
        else
            sprintf(path, s_chr_s_0002_d_mob, name, data->scriptSlot);
    } else
        sprintf(path, s_chr_s_0002_mob, name);
}

static inline void LoadEyeTextures(int id, Actor *data, Actor *actor)
{
    if (actor->settings->flags & ACTOR_SETTING_EYE_TEXTURES) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0002_d_txb, Chara_GetName(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0002_txb, Chara_GetName(id));
        ActorTextures_Load(&actor->eyeTextures, buf);
    }
}

static inline void PosePartnerHands(int id, Actor *actor)
{
    switch (id) {
    case 17:
    case 18:
    case 21:
    case 22:
    case 23:
    case 24:
    case 27:
    case 28:
    case 29:
    case 30:
        Actor_SetHands(actor, 0, 1, 0);
        Actor_SetHands(actor, 1, 1, 0);
        break;
    }
}

static inline void AddLookAt(int side, int id, Actor *actor)
{
    Actor_ClearButtons(actor);
    ActorLink *link = &g_ActorMgr[side].node;
    Actor *leader = link->next->actor;
    actor->owner = leader;
    actor->nearestTarget = 0;
    Actor_CreateLookPose(actor);
    if (!CharaId_IsSilentServant(id))
        Actor_InitLookAt(actor);
}

static inline void BindScripts(Actor *actor)
{
    for (int i = 0; i < actor->script.subCount; i++) {
        actor->script.subs[i].owner = &actor->script;
        actor->script.subs[i].base = actor->script.base;
    }
}

static inline void UseBaseModel(Actor *actor)
{
    switch (actor->settings->baseModel) {
    case 0:
        Model_SetBaseModel(&actor->model, &g_CommonModelA);
        break;
    case 1:
        Model_SetBaseModel(&actor->model, &g_CommonModelB);
        break;
    }
}

static inline void SetBaseMotions(Actor *actor)
{
    if (actor->settings->baseModel == 0)
        MotionSet_SetPak(actor->motionSet, 2, CommonUi_GetMotionPak(0));
    else if (actor->settings->baseModel == 1)
        MotionSet_SetPak(actor->motionSet, 2, CommonUi_GetMotionPak(1));
}

static inline void SetIds(Actor *actor, int side, int kind, int id, int slot, int flags)
{
    actor->id = id;
    actor->kind = kind;
    actor->scriptSlot = kind;
    actor->group = side;
    actor->flags = 0;
    actor->assetFlags = 0;
    actor->linkId = slot;
    actor->assetFlags |= flags;
}

static inline void HideGlasses(int id, Actor *actor)
{
    switch (id) {
    case 0:
    case 1:
        Actor_ShowGlasses(actor, 0);
        break;
    }
}

Actor *Chara_LoadModel(int side, int kind, int id, int slot, Addr charaId, bool player, Addr params, int arg7,
    int unused, int variantIndex, int variant, bool quiet, bool force, bool isEx, bool async)
{
    int mode = 0, flags = 0;
    GameState *gameState = &g_GameState;
    char path[0x40];
    char *unusedPath = path;
    REF(Eq) paletteParams[4];
    const char *name = g_CharaNames[id];
    if (isEx) {
        flags = 2;
        mode = 0x1000;
    }
    Actor *data = (Actor *)Chara_LoadData(id, mode, variantIndex, variant, async);
    Actor *actor;
    if (async)
        actor = new (1) ActorC;
    else
        actor = new ActorC;
    if (actor)
        actor->async = async;
    if (player) {
        DList_InsertBefore((DListNode *)&g_ActorMgr[side].node, (DListNode *)&actor->node);
        DList_InsertBefore((DListNode *)&g_ActorMgr[side].link, (DListNode *)&actor->link);
        actor->owner = &g_ActorMgr[side];
    }
    SetIds(actor, side, kind, id, slot, flags);
    if ((g_GameState.flags) & GAME_DUNGEON)
        Actor_SetDrawDistance(actor, 23.0f);
    else
        Actor_SetDrawDistance(actor, 16.0f);
    memset(actor->name, 0, 0x10);
    if (actor->assetFlags & ACTOR_ASSET_EX_VERSION)
        sprintf(path, s_chr_s_0000_ex_dat, name);
    else
        sprintf(path, s_chr_s_0000_dat, name);
    CharaData_GetScript((CharacterData *)data, (unsigned int *)&actor->script, (UAddr)path);
    actor->script.subCount = 2;
    if (async) {
        actor->script.subs = NewScripts(actor->script.subCount);
    } else
        actor->script.subs = (Script *)__vec_new(0, actor->script.subCount, 0xE0, Script_Init);
    BindScripts(actor);
    actor->script.exitCode = 0;
    actor->actions = (int *)(actor->script.base + ((int *)actor->script.base)[0]);
    actor->aiStates = (Addr)actor->script.base + ((int *)actor->script.base)[1];
    actor->rules = (ActorRule *)(actor->script.base + ((int *)actor->script.base)[2]);
    actor->altRules = (ActorRule *)(actor->script.base + ((int *)actor->script.base)[3]);
    actor->settings = (ActorSettings *)((Addr)actor->script.base + ((int *)actor->script.base)[4]);
    actor->aiParams = (ActorAiParams *)((Addr)actor->script.base + ((int *)actor->script.base)[5]);
    paletteParams[0] = (Eq *)((Addr)actor->script.base + ((int *)actor->script.base)[6]);
    paletteParams[1] = (Eq *)((Addr)actor->script.base + ((int *)actor->script.base)[7]);
    paletteParams[2] = (Eq *)((Addr)actor->script.base + ((int *)actor->script.base)[8]);
    paletteParams[3] = (Eq *)((Addr)actor->script.base + ((int *)actor->script.base)[9]);
    SetFloorScripts(actor);
    actor->f1BA4 = (Addr)actor->script.base + ((int *)actor->script.base)[14];
    if (player) {
        Actor_ResetAiScript(actor, (const int *)AS_POINTER(actor->floorScript));
        Actor_ResetAiScript(actor, (const int *)AS_POINTER(actor->aiScript));
    }
    actor->respawnTime = 0;
    actor->respawnEvent = -1;
    actor->leader = 0;
    actor->partner = 0;
    actor->charaId = charaId;
    actor->data = (void *)params;
    Chara_InitParams(actor, arg7, (void *)params, 0);
    if (player && kind != 0 && kind != 1)
        Chara_InitMp(actor);
    Chara_LoadModelFiles((CharacterData *)data, CharaData_GetModelFlags(actor->settings, id), 0, player, async);
    BuildModelPath(path, data, actor, name, variant);
    CharaData_GetModel((CharacterData *)data, &actor->model, (Addr)path, async);
    actor->modelVariant = variant;
    if (player)
        Model_SetScale(&actor->model, actor->settings->modelScale);
    else {
        Actor_SetScale(actor, actor->settings->scale);
        Model_SetScale(&actor->model, actor->settings->scale);
    }
    Model_SetFlags(&actor->model, 1);
    actor->motionSet = MotionSet_New(&actor->model, 8, async);
    if (player)
        actor->motionSet->flags |= MOTION_SET_FADE;
    BuildMotionPath(path, data, actor, name);
    int motionPak;
    CharaData_GetMotionPak((CharacterData *)data, 0, &motionPak, (Addr)path, 0, async);
    MotionSet_SetPak(actor->motionSet, 0, motionPak);
    SetBaseMotions(actor);
    bool usesSecondPak = false;
    if (force) {
        if (actor->settings->flags & ACTOR_SETTING_SECOND_MOTION_PAK)
            usesSecondPak = true;
    } else if ((actor->settings->flags & ACTOR_SETTING_SECOND_MOTION_PAK) && Area_UsesMotionPak4())
        usesSecondPak = true;
    if (usesSecondPak) {
        if (data->scriptSlot >= 0)
            sprintf(path, s_chr_s_0005_d_mob, name, data->scriptSlot);
        else
            sprintf(path, s_chr_s_0005_mob, name);
        CharaData_GetMotionPak((CharacterData *)data, 4, &motionPak, (Addr)path, 0, async);
        MotionSet_SetPak(actor->motionSet, 4, motionPak);
    }
    actor->variant = variantIndex;
    if ((actor->settings->flags & ACTOR_SETTING_OBJECT_SCRIPT) && player && actor->scriptSlot + 10 < 32) {
        if (isEx)
            sprintf(path, s_chr_s_obj_ex_dat, name);
        else
            sprintf(path, s_chr_s_obj_dat, name);
        FieldObj_LoadScript(path, actor->scriptSlot + 10);
    }
    if (actor->settings->flags & ACTOR_SETTING_UV_ANIM) {
        sprintf(path, s_chr_s_0004_tab, name);
        CharaData_GetUvAnimPak((CharacterData *)data, (int *)&actor->attachment, (Addr)path, 0);
        MotionSet_SetUvAnims(actor->motionSet, (Addr)actor->attachment);
    }
    if (variant == 2 || variant == 3)
        actor->textures = Chara_LoadTextures(id, variantIndex, variant, &actor->model, async);
    if (!((g_GameState.flags) & GAME_DUNGEON) || ((g_GameState.flags) & GAME_DUNGEON_SHADOWS))
        actor->effect = Shadow_Create(&actor->model);
    actor->model.position.x = 0.0f;
    actor->model.position.y = 0.0f;
    actor->model.position.z = 0.0f;
    Mat matrix;
    Vfpu_Mat4Identity(&matrix);
    memcpy(&actor->right, &matrix, 0x40);
    Model_Update(&actor->model);
    if (player) {
        AddLookAt(side, id, actor);
    } else if (!quiet) {
        if (LookAtNpc_HasParams(id) == 1 && !CharaId_IsSilentServant(id))
            Actor_InitLookAtNpc(actor, id);
    }
    if (actor->settings->hasHands) {
        Actor_SetHands(actor, 0, 0, 0);
        Actor_SetHands(actor, 1, 0, 0);
    }
    Model_ShowMesh(&actor->model, s_shadowShape, 0);
    Model_ShowMesh(&actor->model, s_peafowl_bShape, 0);
    HideWeapons(actor);
    HideGlasses(id, actor);
    if (player) {
        PosePartnerHands(id, actor);
    }
    Actor_SelectFace(actor, 0);
    actor->textureSet = data->script2.frameCode;
    Actor_SetBlinkMode(actor, 0);
    Model_GetWorldMatrixById(&actor->model, 0x10, &matrix);
    actor->footRestHeight = matrix.w.y;
    Actor_ShowCheek(actor, 0);
    int scene = g_GameState.area;
    SelectAnkleForArea(actor, scene);
    UseBaseModel(actor);
    actor->groundNormal.x = 0.0f;
    actor->groundNormal.y = 1.0f;
    actor->groundNormal.z = 0.0f;
    for (int i = 0; i < 4; i++) {
        if (paletteParams[i]->texture != -1) {
            Addr key = Model_GetTexture(&actor->model, paletteParams[i]->texture);
            if (key) {
                Eq *palette = paletteParams[i];
                PaletteAnim_SetParams(actor->paletteAnims + i, palette->row, palette->start, palette->backwards,
                    palette->count, palette->speed);
                PaletteAnim_SetTexture(&actor->paletteAnims[i], (Texture *)key);
                Model_SetFlags(&actor->model, 0x1000);
            }
        }
    }
    if (player)
        Actor_OnLoadedStub(actor);
    if (actor->settings->flags & ACTOR_SETTING_ANIM_PAK) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0000_d_fcb, Chara_GetName(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0000_fcb, Chara_GetName(id));
        Addr file = (Addr)File_Load(buf, 0, 0, -1, 0, 0);
        if (file) {
            actor->file = file;
            CharaAnimPaks_Load(&actor->animPaks, (void *)file, 0);
            ActorCallback_Set(&actor->materialAnimCallback, actor, (Addr)Chara_SetMaterialAnimById);
            actor->model.boneListener = &actor->materialAnimCallback;
        }
    }
    LoadEyeTextures(id, data, actor);
    LoadMouthTextures(id, data, actor);
    LoadCostumeTextures(id, data, actor);
    if (player && (actor->settings->flags & ACTOR_SETTING_DUNGEON_ICON))
        Chara_LoadDungeonIcon(actor->id, actor->variant, (actor->assetFlags & ACTOR_ASSET_EX_VERSION) != 0, async);
    Actor_InitCostume(actor, id, g_Save.costumePart0, g_Save.costumePart1, g_Save.costumePart2, g_Save.glassColor,
        g_Save.legColor, g_Save.accessoryFlags, g_Save.accessoryFlags2);
    Actor_AttachDefaultEffect(actor, id, variantIndex);
    return actor;
}

typedef struct AreaShapeOwner {
    char pad00[12];
    REF(void) owner;
} AreaShapeOwner;

static inline void DetachPaletteAnims(Actor *actor)
{
    int i = 0;
    do {
        PaletteAnim_Detach(&actor->paletteAnims[i]);
    } while (++i < 4);
}

void Chara_ReleaseResources(Actor *actor, unsigned char full)
{
    CharacterData *entry = CharaData_Find(actor->id);
    int i;
    Actor_FreeCostumePalettes(actor, actor->id);
    DetachPaletteAnims(actor);
    // Original bug: actor is tested only after it has been used.
    if (actor) {
        actor->model.boneListener = 0;
        ActorCallback_Clear(&actor->materialAnimCallback);
        CharaAnimPaks_Release(&actor->animPaks);
    }
    if (actor->linkId != -1) {
        AreaShapeOwner *shape = (AreaShapeOwner *)AreaShape_FindById(actor->linkId);
        if (shape)
            shape->owner = 0;
    }
    if (!actor->kind)
        Actor_ReleaseLookAt(actor);
    Actor_ClearRotationList(actor);
    if (full) {
        ActorMgr_Remove(actor);
        Actor_DeleteLookPose(actor);
    } else {
        Actor_ReleaseLookAtNpc(actor);
    }
    CharaData_ReleaseModel(entry, (Addr)&actor->model);
    if (full && (actor->settings->flags & ACTOR_SETTING_DUNGEON_ICON))
        Chara_FreeDungeonIcon(actor->id, actor->variant, (actor->assetFlags & ACTOR_ASSET_EX_VERSION) != 0);

    ActorTextures_Release(&actor->costumeTextures);
    ActorTextures_Release(&actor->mouthTextures);
    ActorTextures_Release(&actor->eyeTextures);
    if (actor->file) {
        File_Free((void *)AS_POINTER(actor->file));
        actor->file = 0;
    }
    if ((actor->flags & ACTOR_OWNS_DATA) && actor->data) {
        Mem_Free(actor->data);
        actor->data = 0;
    }
    if (actor->effect)
        Shadow_Delete((Shadow *)actor->effect);
    if (actor->textures)
        Chara_FreeTextures((CharaTextures *)actor->textures);
    MotionSet_SetPak(actor->motionSet, 2, 0);
    for (i = 0; i < actor->motionSet->count; ++i) {
        void *pak = actor->motionSet->paks[i];
        if (pak)
            CharaData_ReleaseMotionPak(entry, (MotionPak *)pak, i);
    }
    MotionSet_Delete(actor->motionSet);
    if (actor->attachment)
        CharaData_ReleaseUvAnimPak(entry, (Addr)actor->attachment);
    if ((actor->settings->flags & ACTOR_SETTING_OBJECT_SCRIPT) && full) {
        int slot = actor->scriptSlot + 10;
        if (slot < 32)
            FieldObj_LoadScript(0, slot);
    }
    Script_Release(&actor->script);
    Actor_Dtor(actor, 3);
}

CharacterData *Chara_LoadData(int id, unsigned int flags, int arg10, int arg0C, unsigned char mode)
{
    char path[64];
    if (id == -1)
        return 0;
    CharacterData *entry = CharaData_Find(id);
    if (entry)
        return entry;
    if (mode)
        entry = new (Heap3_NewTagged(sizeof(CharacterData), 1)) CharacterData;
    else
        entry = new CharacterData;

    DList_Init(&entry->node);
    entry->node.data = entry;
    entry->id = id;
    entry->flags = flags;
    entry->costume = arg10;
    entry->variant = arg0C;
    entry->group = -1;
    for (int i = 0; i < 8; ++i)
        entry->motionPaks[i] = 0;
    entry->uvAnimPak = 0;
    entry->texBank = 0;
    entry->f18 = 0;
    entry->effectPack = 0;
    entry->group = CharaId_GetBase(id);
    DList_InsertBefore(&g_CharaDataList, &entry->node);
    if (entry->flags & CHARA_DATA_EX_VERSION)
        sprintf(path, s_chr_s_0000_ex_dat_2, g_CharaNames[CharaId_GetBase(id)]);
    else
        sprintf(path, s_chr_s_0000_dat_2, g_CharaNames[CharaId_GetBase(id)]);
    entry->file = File_Load(path, 0, 0, -1, 0, 0);
    return entry;
}

#ifdef CCC_PORT
extern "C" DungeonIcon DungeonIcon_Find(int, int, bool, unsigned char);

// On the PSP a returned struct is an output pointer. Other machines pass the two in different ways.
inline void DungeonIcon_Find(DungeonIcon *out, int id, int key, unsigned char isEx)
{
    *out = DungeonIcon_Find(id, key, isEx != 0, 0);
}
#else
extern "C" {
void DungeonIcon_Find(struct DungeonIcon *, int, int, unsigned char);
}
#endif

void Chara_LoadDungeonIcon(int id, int variant, unsigned char isEx, unsigned char async)
{
    struct DungeonIcon icon;
    DungeonIcon_Find(&icon, id, variant, isEx);
    if (icon.filename)
        TexBank_Load((char *)icon.filename, icon.id, async);
}

void Chara_FreeDungeonIcon(int charaId, int costume, unsigned char unused)
{
    struct DungeonIcon icon;
    DungeonIcon_Find(&icon, charaId, costume, unused);
    if (icon.filename)
        TexBank_Free(icon.id);
}

typedef struct CharacterTexture {
    int slot;
    char texture[0x14];
    int character;
    int kind;
} CharacterTexture;

void *Chara_LoadTextures(int character, int variant, int kind, Model *slot, unsigned char mode)
{
    char path[256];
    CharacterTexture *entry;
    if (mode)
        entry = (CharacterTexture *)Heap3_NewTagged(sizeof(CharacterTexture), 1);
    else
        entry = (CharacterTexture *)Mem_New(sizeof(CharacterTexture));
    entry->kind = kind;
    entry->character = character;
    entry->slot = (Addr)slot;

    switch (kind) {
    case 2:
        if (variant >= 0)
            sprintf(path, s_chr_s_0004_d0_txb, Chara_GetName(character), variant);
        else
            sprintf(path, s_chr_s_0004_txb, Chara_GetName(character));
        break;
    case 3:
        if (variant >= 0)
            sprintf(path, s_chr_s_0006_d0_txb, Chara_GetName(character), variant);
        else
            sprintf(path, s_chr_s_0006_txb, Chara_GetName(character));
        break;
    }
    if (!TexPack_Load(path, (ActorTextures *)entry->texture, mode)) {
        Mem_Free(entry);
        entry = 0;
    }
    return entry;
}

struct CharaTextures {
    REF(void) model;
    TexBankEntry bank;
};

void Chara_FreeTextures(CharaTextures *set)
{
    if (set == 0) {
        return;
    }
    TexBank_Destroy(&set->bank);
    Mem_Free(set);
}

typedef struct DeathTextures {
    REF(void) model;
    TexBankEntry bank;
    char pad14[8];
    int variant;
} DeathTextures;

void Chara_SetDeathTextures(void *set, int index)
{
    char name[256];
    int part, i;
    if (!set)
        return;
    switch (((DeathTextures *)set)->variant) {
    case 2:
        for (part = 0; part < 4; ++part) {
            switch (part) {
            case 0:
                sprintf(name, s_death_arm_02d, index + 1);
                break;
            case 1:
                sprintf(name, s_death_body_02d, index + 1);
                break;
            case 2:
                sprintf(name, s_death_face_02d, index + 1);
                break;
            case 3:
                sprintf(name, s_death_leg_02d, index + 1);
                break;
            }
            for (i = 0; i < ((DeathTextures *)set)->bank.count; ++i) {
                if (strstr(PackFile_GetName((ObjFilePack *)(((DeathTextures *)set)->bank.file), i), name)) {
                    switch (part) {
                    case 0:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_arm,
                            (&((TexRef *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    case 1:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_body,
                            (&((TexRef *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    case 2:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_face,
                            (&((TexRef *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    case 3:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_leg,
                            (&((TexRef *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        sprintf(name, s_heart_02d, index + 1);
        for (i = 0; i < ((DeathTextures *)set)->bank.count; ++i) {
            if (strstr(PackFile_GetName((ObjFilePack *)(((DeathTextures *)set)->bank.file), i), name)) {
                Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_heart,
                    (&((TexRef *)((DeathTextures *)set)->bank.textures)[i]));
                break;
            }
        }
        break;
    }
}

int Chara_FindIdByName(const char *name)
{
    int i = 0;
    if (i < g_CharaNameCount) {
        char (*current)[5] = g_CharaNames + i;
        do {
            if (strcmp(*current, name) == 0)
                return i;
            ++i;
            ++current;
        } while (i < g_CharaNameCount);
    }
    return -1;
}

struct Actor;

const char *Chara_GetName(int charaId)
{
    if (charaId >= 0 && (unsigned)charaId < 256)
        return (const char *)&g_CharaNames[charaId];
    return 0;
}

void Chara_SetCharaId(Actor *actor, int charaId)
{
    if (actor->kind == ACTOR_KIND_PLAYER) {
        return;
    }
    if (actor->kind == ACTOR_KIND_SERVANT) {
        return;
    }
    actor->charaId = charaId;
    Chara_InitParams(actor, 1, actor->data, 1);
    Chara_RecalcMaxMp(actor, 0);
    Chara_FillMp(actor, 1, 0);
}

int Chara_GetKind(Actor *actor)
{
    return CharaId_Kind((int)(actor->charaId));
}

void Chara_LoadAtk(AttackOwner *actor)
{
    switch (Chara_GetKind((Actor *)actor)) {
    case 1:
        if (actor->special) {
            actor->attack = Heap3_NewTagged(58, 1);
        } else {
            actor->attack = Mem_New(58);
        }
        ServantAtk_Get(actor->attack, (Addr)(actor->identity));
        break;
    case 2:
        if (actor->special) {
            actor->attack = Heap3_NewTagged(54, 1);
        } else {
            actor->attack = Mem_New(54);
        }
        EnemyAtk_Get(actor->attack, (Addr)actor->identity);
        break;
    default:
        actor->attack = 0;
        break;
    }
}

int Chara_GetHp(Actor *actor)
{
    int hp = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            hp = ((ServantParam *)actor->data)->hp;
            break;
        case 2:
            hp = ((EnemyParam *)actor->data)->hp;
            break;
        }
    }
    return hp;
}

int Chara_GetMaxHp(Actor *actor)
{
    int maxHp = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            maxHp = ((ServantParam *)actor->data)->maxHp;
            break;
        case 2:
            maxHp = ((EnemyParam *)actor->data)->maxHp;
            break;
        }
    }
    return maxHp;
}

struct ActorVitals {
    char pad00[0x48];
    int maximum;
    int f4C;
    int current;
};

static inline int SetMaxHpClampVital(const int &value, const int &minimum, const int &limit)
{
    int result;
    if (value < minimum) {
        result = minimum;
    } else if (value > limit) {
        result = limit;
    } else {
        result = value;
    }
    return result;
}

void Chara_SetMaxHp(Actor *actor, int maximum)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 1: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        vitals->maximum = maximum;
        vitals->current = SetMaxHpClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        vitals->maximum = maximum;
        vitals->current = SetMaxHpClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

static inline int SetHpClampVital(const int &value, const int &minimum, const int &limit)
{
    int result;
    if (value < minimum) {
        result = minimum;
    } else if (value > limit) {
        result = limit;
    } else {
        result = value;
    }
    return result;
}

void Chara_SetHp(Actor *actor, int health)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 1: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = health;
        vitals->current = current;
        vitals->current = SetHpClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = health;
        vitals->current = current;
        vitals->current = SetHpClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

static inline int AddHpClampVital(const int &value, const int &minimum, const int &limit)
{
    int result;
    if (value < minimum) {
        result = minimum;
    } else if (value > limit) {
        result = limit;
    } else {
        result = value;
    }
    return result;
}

void Chara_AddHp(Actor *actor, int change)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 1: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = (int)((unsigned int)vitals->current + change);
        vitals->current = current;
        vitals->current = AddHpClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = (int)((unsigned int)vitals->current + change);
        vitals->current = current;
        vitals->current = AddHpClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

static inline int AddHpRatioClampVital(const int &value, const int &minimum, const int &limit)
{
    int result;
    if (value < minimum) {
        result = minimum;
    } else if (value > limit) {
        result = limit;
    } else {
        result = value;
    }
    return result;
}

void Chara_AddHpRatio(Actor *actor, float ratio)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 1: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = AddHpRatioClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        ActorVitals *vitals = (ActorVitals *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = AddHpRatioClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

float Chara_GetHpPercent(Actor *actor)
{
    float ratio = 0.0f;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            ratio = ((float)((ServantParam *)actor->data)->hp / (float)((ServantParam *)actor->data)->maxHp) * 100.0f;
            break;
        case 2:
            ratio = ((float)((EnemyParam *)actor->data)->hp / (float)((EnemyParam *)actor->data)->maxHp) * 100.0f;
            break;
        }
    }
    return ratio;
}

int Chara_GetMp(Actor *actor)
{
    int mp = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            mp = ((MasterParam *)actor->data)->mp;
            break;
        case 1:
            mp = ((ServantParam *)actor->data)->mp;
            break;
        case 2:
            mp = ((EnemyParam *)actor->data)->mp;
            break;
        }
    }
    return mp;
}

int Chara_GetMaxMp(Actor *actor)
{
    int maxMp = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            maxMp = ((MasterParam *)actor->data)->maxMp;
            break;
        case 1:
            maxMp = ((ServantParam *)actor->data)->maxMp;
            break;
        case 2:
            maxMp = ((EnemyParam *)actor->data)->maxMp;
            break;
        }
    }
    return maxMp;
}

void Chara_SetMp(Actor *actor, int value)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 0: {
        ShortGauge *gauge = (ShortGauge *)actor->data;
        gauge->current = (short)value;
        gauge->current = ClampShort(gauge->current, 0, gauge->maximum);
        break;
    }
    case 1: {
        WideGauge *vitals = (WideGauge *)actor->data;
        vitals->current = value;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        WideGauge *vitals = (WideGauge *)actor->data;
        vitals->current = value;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

void Chara_AddMp(Actor *actor, int change)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 0: {
        ShortGauge *gauge = (ShortGauge *)actor->data;
        gauge->current = (short)((unsigned int)gauge->current + change);
        gauge->current = ClampShort(gauge->current, 0, gauge->maximum);
        break;
    }
    case 1: {
        WideGauge *vitals = (WideGauge *)actor->data;
        int current = (int)((unsigned int)vitals->current + change);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        WideGauge *vitals = (WideGauge *)actor->data;
        int current = (int)((unsigned int)vitals->current + change);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

void Chara_AddMpRatio(Actor *actor, float ratio)
{
    if (!actor->data) {
        return;
    }
    switch (Chara_GetKind(actor)) {
    case 0: {
        ShortGauge *gauge = (ShortGauge *)actor->data;
        gauge->current = (short)(int)(gauge->current + gauge->maximum * ratio);
        gauge->current = ClampShort(gauge->current, 0, gauge->maximum);
        break;
    }
    case 1: {
        WideGauge *vitals = (WideGauge *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    case 2: {
        WideGauge *vitals = (WideGauge *)actor->data;
        int current = (int)(vitals->current + vitals->maximum * ratio);
        vitals->current = current;
        vitals->current = ClampVital(vitals->current, 0, vitals->maximum);
        break;
    }
    }
}

typedef struct Param {
    char pad[0x12];
    short smallMax, small;
    char gap[0x36];
    int max;
    int gap50, current;
} Param;

float Chara_GetMpPercent(Actor *actor)
{
    float result = 0;
    if (actor->data)
        switch (Chara_GetKind(actor)) {
        case 0: {
            Param *param = (Param *)actor->data;
            int max = param->smallMax;
            if (max)
                result = ((float)param->small / (float)max) * 100.0f;
            break;
        }
        case 1: {
            Param *param = (Param *)actor->data;
            int max = param->max;
            if (max)
                result = ((float)param->current / (float)max) * 100.0f;
            break;
        }
        case 2: {
            Param *param = (Param *)actor->data;
            int max = param->max;
            if (max)
                result = ((float)param->current / (float)max) * 100.0f;
            break;
        }
        }
    return result;
}

int Chara_GetParamId(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            result = ((MasterParam *)actor->data)->id;
            break;
        case 1:
            result = ((ServantParam *)actor->data)->id;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->id;
            break;
        }
    }
    return result;
}

int Chara_GetBaseId(Actor *actor)
{
    int baseId = 0x22;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            baseId = 0x1F;
            break;
        case 1:
            baseId = ((ServantParam *)actor->data)->baseId;
            break;
        case 2:
            baseId = ((EnemyParam *)actor->data)->baseId;
            break;
        }
    }
    return baseId;
}

void Chara_SetLevel(Actor *actor, int level)
{
    if (!actor->data)
        return;
    switch (Chara_GetKind(actor)) {
    case 0:
        ((MasterParam *)actor->data)->level = level;
        break;
    case 1:
        ((ServantParam *)actor->data)->level = level;
        break;
    case 2:
        ((EnemyParam *)actor->data)->level = level;
        break;
    }
}

short Chara_GetExp(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->exp;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->exp;
            break;
        }
    }
    return result;
}

short Chara_GetMoney(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->money;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->money;
            break;
        }
    }
    return result;
}

short Chara_GetDropRate(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->dropRate;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->dropRate;
            break;
        }
    }
    return result;
}

int Chara_GetDropKind(Actor *actor, int alternate)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ServantParam *params = (ServantParam *)actor->data;
            if (!alternate)
                result = params->dropKind;
            else
                result = params->otherDropKind;
            break;
        }
        case 2: {
            EnemyParam *params = (EnemyParam *)actor->data;
            if (!alternate)
                result = params->dropKind;
            else
                result = params->otherDropKind;
            break;
        }
        }
    }
    return result;
}

int Chara_GetDropId(Actor *actor, int alternate)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ServantParam *params = (ServantParam *)actor->data;
            if (!alternate)
                result = params->dropId;
            else
                result = params->otherDropId;
            break;
        }
        case 2: {
            EnemyParam *params = (EnemyParam *)actor->data;
            if (!alternate)
                result = params->dropId;
            else
                result = params->otherDropId;
            break;
        }
        }
    }
    return result;
}

short Chara_GetRareDropRate(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->rareDropRate;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->rareDropRate;
            break;
        }
    }
    return result;
}

int Chara_GetScaledMaxHp(Actor *actor, int unused)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            ServantParam *servantParam = (ServantParam *)actor->data;
            result = servantParam->maxHp;
            if (Save_GetDifficulty() == 2 && !(servantParam->flags & SERVANT_HARD_HP_ADDED)) {
                servantParam->flags |= SERVANT_HARD_HP_ADDED;
                result = (int)((float)result * 1.25f);
            }
            break;
        }
        case 2:
            result = ((EnemyParam *)actor->data)->maxHp;
            break;
        }
    }
    return result;
}

struct P {
    int a;
    int b;
};

void Chara_RecalcMaxMp(Actor *actor, unsigned char mode)
{
    if (actor->charaId != -1) {
        struct P state;
        state.a = (Addr)actor->data;
        state.b = actor->charaId;
        MasterParam_CalcMaxMp((State *)&state, mode);
    }
}

void Chara_FillHp(Actor *actor, unsigned char skips, int unused)
{
    if (actor->charaId != -1 && actor->data && !skips)
        Chara_SetHp(actor, Chara_GetMaxHp(actor));
}

void Chara_FillMp(Actor *actor, unsigned char skips, int unused)
{
    if (actor->charaId != -1 && actor->data && !skips)
        Chara_SetMp(actor, Chara_GetMaxMp(actor));
}

int Chara_GetStrength(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->strength;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->strength;
            break;
        }
    }
    return result;
}

int Chara_GetEndurance(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->endurance;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->endurance;
            break;
        }
    }
    return result;
}

int Chara_GetAgility(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->agility;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->agility;
            break;
        }
    }
    return result;
}

int Chara_GetMagic(Actor *actor)
{
    int result = -1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->magic;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->magic;
            break;
        }
    }
    return result;
}

int Chara_GetLuck(Actor *actor)
{
    int luck = -1;
    if (actor->data) {
        int kind = Chara_GetKind(actor);
        if (kind < 2) {
            if (kind > 0)
                luck = ((ServantParam *)actor->data)->luck;
        } else if (kind < 3) {
            luck = ((EnemyParam *)actor->data)->luck;
        }
    }
    return luck;
}

short Chara_GetAilmentResist(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->ailmentResist;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->ailmentResist;
            break;
        }
    }
    return result;
}

short Chara_GetEffectResist2(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->effectResist2;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->effectResist2;
            break;
        }
    }
    return result;
}

short Chara_GetEffectResist3(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->effectResist3;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->effectResist3;
            break;
        }
    }
    return result;
}

short Chara_GetEffectResist4(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->effectResist4;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->effectResist4;
            break;
        }
    }
    return result;
}

short Chara_GetEffectResist5(Actor *actor)
{
    short result = 0;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 1:
            result = ((ServantParam *)actor->data)->effectResist5;
            break;
        case 2:
            result = ((EnemyParam *)actor->data)->effectResist5;
            break;
        }
    }
    return result;
}

int Chara_GetMainSkill(Actor *actor, int index, unsigned char skipCheck, unsigned char variant)
{
    int skill = -1;
    if (actor->skillTable && index < 10) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            int set = actor->charaId;
            const short *table = actor->skillTable;
            if (set >= 0x28 && set < 0x42) {
                skill = ServantSkill_Get(actor->id, set, 0, index, variant);
            } else {
                skill = table[index + 11];
            }
            break;
        }
        case 2:
            skill = actor->skillTable[index + 11];
            break;
        }
    }

    if (skill != -1 && !skipCheck) {
        int selected = -1;
        if (Skill_TryPayMp(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}

int Chara_GetExtraSkill(Actor *actor, int index, unsigned char mode)
{
    int skill = -1;
    if (actor->skillTable && index < 6) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            int set = actor->charaId;
            const short *table = actor->skillTable;
            if (set >= 0x28 && set < 0x42) {
                skill = ServantSkill_Get(actor->id, set, 1, index, mode);
            } else {
                skill = table[index + 21];
            }
            break;
        }
        case 2:
            skill = actor->skillTable[index + 21];
            break;
        }
    }

    if (skill != -1) {
        int selected = -1;
        if (Skill_TryPayMp(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}

int Chara_GetSpecialSkill(Actor *actor, unsigned char skipCheck, unsigned char variant, int unused)
{
    int skill = -1;
    if (actor->skillTable) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            const short *table = actor->skillTable;
            int set = actor->charaId;

            if (set >= 0x28 && set < 0x42) {
                skill = ServantSkill_Get(actor->id, set, 5, 0, variant);
            } else {
                skill = table[28];
            }
            break;
        }
        }
    }

    if (skill != -1 && !skipCheck) {
        int selected = -1;
        if (Skill_TryPayMp(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}

int Chara_GetSkill(Actor *actor, int index, unsigned char skipCheck, bool variant)
{
    if (index < 10) {
        return Chara_GetMainSkill(actor, index, skipCheck, variant);
    }
    return Chara_GetSpecialSkill(actor, skipCheck, variant, skipCheck);
}

struct InitParamsParam {
    char p[0x6C];

    InitParamsParam() { ServantParam_Ctor((ServantParam *)this); }
};

inline void SetMasterParams(Actor *actor, int id, void *data, int ownsData)
{
    if (data && !ownsData)
        actor->data = data;
    else {
        if (!ownsData || !data) {
            if (actor->async)
                actor->data = Heap3_NewTagged(0x16, 1);
            else
                actor->data = Mem_New(0x16);
            actor->flags |= ACTOR_OWNS_DATA;
            data = actor->data;
        } else
            actor->data = data;
        MasterParam_Copy((MasterParam *)data, (Addr)((void *)AS_POINTER(actor->charaId)));
    }
}

inline void SetServantParams(Actor *actor, int id, void *data, int ownsData)
{
    if (data && !ownsData)
        actor->data = data;
    else {
        if (!ownsData || !data) {
            if (actor->async)
                actor->data = new (1) InitParamsParam;
            else
                actor->data = new InitParamsParam;
            actor->flags |= ACTOR_OWNS_DATA;
        } else
            actor->data = data;
        ServantParam_Copy(
            (ServantParam *)actor->data, (UAddr)((void *)AS_POINTER(actor->charaId)), g_Save.servantLevel);
    }
}

inline void SetEnemyParams(Actor *actor, int level, void *data, int ownsData)
{
    if (data && !ownsData)
        actor->data = data;
    else {
        if (!ownsData || !data) {
            if (actor->data) {
                Mem_Free(actor->data);
                actor->data = 0;
            }
            if (actor->async)
                actor->data = Heap3_NewTagged(0x58, 1);
            else
                actor->data = Mem_New(0x58);
            actor->flags |= ACTOR_OWNS_DATA;
        } else
            actor->data = data;
        EnemyParam_Copy((EnemyParam *)actor->data, (Addr)((void *)AS_POINTER(actor->charaId)), level);
    }
}

void Chara_InitParams(Actor *actor, int level, void *data, bool ownsData)
{
    switch (Chara_GetKind(actor)) {
    case 0:
        SetMasterParams(actor, level, data, ownsData);
        break;
    case 1:
        SetServantParams(actor, level, data, ownsData);
        break;
    case 2:
        SetEnemyParams(actor, level, data, ownsData);
        break;
    default:
        actor->data = 0;
        break;
    }
}

static inline int IsSavedServantKind(int kind)
{
    if (kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH ||
        kind == CHARA_ELIZABETH_PARTNER) {
        return 1;
    }
    return 0;
}

int Chara_GetLevel(Actor *actor)
{
    int level = 1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            level = ((MasterParam *)actor->data)->level;
            break;
        case 1: {
            if (IsSavedServantKind(actor->id)) {
                level = g_Save.servantLevel;
                break;
            }
            level = ((ServantParam *)actor->data)->level;
            int difficulty = Save_GetDifficulty();
            if (difficulty > 0 && difficulty == 2) {
                level += 3;
            }
            break;
        }
        case 2: {
            level = ((EnemyParam *)actor->data)->level;
            int difficulty = Save_GetDifficulty();
            if (difficulty > 0 && difficulty == 2) {
                level += 3;
            }
            break;
        }
        }
    }
    return level;
}

extern "C" {
}

int Chara_GetGalleryRank(int kind)
{
    int result = 0;
    int group = -1;
    switch (kind) {
    case 2:
        group = 0;
        break;
    case 3:
        group = 1;
        break;
    case 0x22:
        group = 2;
        break;
    case 0xF:
        group = 3;
        break;
    case 0x24:
    case 0x25:
        group = 4;
        break;
    case 0x23:
        group = 5;
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
        group = 6;
        break;
    case 0x27:
        group = 7;
        break;
    case 0x28:
        group = 8;
        break;
    }
    AssetSelection entry = SgEntry_Get(group);
    if (entry.unlocked)
        result = entry.level;
    SgEntry_Dtor(&entry, 2);
    return result;
}

struct Rank {
    int value;
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

static inline int AdjustRank(int value, int skipBonus, int maximum)
{
    if (!skipBonus && !Save_GetDifficulty() && value > 0 && value < 9)
        value++;
    return Clamp(value, 0, maximum);
}

// Original bug: both take the kind as a second argument. It is not passed in Chara_GetInfoRank,
// which works only because the register still holds it.
extern "C" {
#ifdef CCC_PORT
int EnemyId_GetGroupRank(int, int);
int EnemyId_GetRank(int, int);
#define EnemyId_GetGroupRank(id) EnemyId_GetGroupRank(id, kind)
#define EnemyId_GetRank(id) EnemyId_GetRank(id, kind)
#else
extern int EnemyId_GetGroupRank(int);
extern int EnemyId_GetRank(int);
#endif
}

int Chara_GetInfoRank(int source, int kind, int alternate, int maximum, int skipBonus)
{
    int r;
    int id = kind;
    switch (kind) {
    case 34:
    case 35:
    case 36:
    case 37:
    case 39:
    case 40:
    case 41:
        if (alternate >= 0)
            id = alternate;
        r = AdjustRank(Chara_GetGalleryRank(id), skipBonus, maximum);
        break;
    case 61:
    case 66:
    case 71:
    case 76:
    case 81:
    case 86:
    case 91:
    case 96:
    case 101:
    case 106:
    case 111:
    case 116:
    case 121:
    case 126:
    case 131:
    case 136:
    case 141:
    case 146:
    case 151:
        r = AdjustRank(EnemyId_GetGroupRank(source), skipBonus, 9);
        break;
    default:
        r = AdjustRank(EnemyId_GetRank(source), skipBonus, 9);
        break;
    }
    Rank rank;
    rank.value = r;
    return rank.value;
}

int Chara_PickSkillCmd(Actor *actor, int kind)
{
    int list[10];
    int result = 0;
    int n = 0;
    for (int i = 0; i < 10; i++) {
        list[i] = 0;
        int id = Chara_GetSkill(actor, i, 1, 0);
        if (id != -1) {
            int ok = 0;
            if (kind == 0)
                ok = 1;
            else if (kind == 1 && SkillData_Get1A(id))
                ok = 1;
            else if (kind == 2 && !SkillData_Get1A(id))
                ok = 1;
            if (ok)
                list[n++] = i + 0x15;
        }
    }
    if (n > 0) {
        Rng r;
        result = list[r.Next() % n];
    }
    return result;
}

void Chara_LoadCamBank(BattleUnit *unit)
{
    char path[256];
    sprintf(path, s_chr_s_cam_bnk, Chara_GetName(unit->kind));
    unit->camBank = (Addr)CamBank_Load((Addr)path);
}

int Chara_CountSkills(Addr actor)
{
    int count = 0;
    for (int i = 0; i < 0xB; i++) {
        if (Chara_GetSkill((Actor *)actor, i, 1, 0) != -1)
            count++;
    }
    return count;
}
