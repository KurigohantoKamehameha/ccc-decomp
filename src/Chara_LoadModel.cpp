#include "game/vec.h"

#include "game/script_state.h"
#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/field_obj_funcs.h"
#include "game/shadow_funcs.h"
#include "game/libc_funcs.h"
#include "game/actor_callback_funcs.h"
#include "game/chara_funcs.h"
#include "game/actor_textures_funcs.h"
#include "game/common_ui_funcs.h"
#include "game/d_list_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/script_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/look_at_npc_funcs.h"
#include "game/mem_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/file_funcs.h"
#include "game/model_funcs.h"
#include "game/heap3_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_globals.h"
#include "game/actor_flag_groups.h"
#include "game/character_data.h"

struct Mat {
    Vec4A x, y, z, w;
};

struct Eq {
    int texture, row, start, backwards, count;
    float speed;
};
struct ScriptS;

extern "C" {
extern char *g_ArrayHeaderSize;
extern const char s_chr_s_0000_ex_dat[1];
extern const char s_chr_s_0000_dat[1];
extern const char s_chr_s_04d_1d_1d_psp_ex_Im[1];
extern const char s_chr_s_04d_1d_1d_psp_Im[1];
extern const char s_chr_s_04d_psp_Im[1];
extern const char s_chr_s_0002_d_ex_mob[1];
extern const char s_chr_s_0002_d_mob[1];
extern const char s_chr_s_0002_mob[1];
extern const char s_chr_s_0005_d_mob[1];
extern const char s_chr_s_0005_mob[1];
extern const char s_chr_s_obj_ex_dat[1];
extern const char s_chr_s_obj_dat[1];
extern const char s_chr_s_0004_tab[1];
extern const char s_shadowShape[1];
extern const char s_peafowl_bShape[1];
extern const char s_chr_s_0000_d_fcb[1];
extern const char s_chr_s_0000_fcb[1];
extern const char s_chr_s_0002_d_txb[1];
extern const char s_chr_s_0002_txb[1];
extern const char s_chr_s_0003_d_txb[1];
extern const char s_chr_s_0003_txb[1];
extern const char s_chr_s_0010_d_txb[1];
extern const char s_chr_s_0010_txb[1];
extern const char s_chr_s_0011_d_txb[1];
extern const char s_chr_s_0011_txb[1];
Script *func_0898854C(void *, int, int, Script *(*)(Script *), int);
Script *__vec_new(void *, int, int, Script *(*)(Script *));
int Area_GetFloor(int);
int Area_UsesMotionPak4(void);
int func_08821E40(int);
int Area_UsesSecondAnkle(void);
void func_0881F7B8(Actor *);
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

inline void *operator new(unsigned int size, int tag)
{
    return Heap3_NewTagged(size, tag);
}

struct ActorC : Actor {
    ActorC() { Actor_Ctor(this); }
};

inline Script *Scripts(int n)
{
    Script *s = 0;
    int k = n;
    int off = (int)Heap3_NewArrayTagged((int)(g_ArrayHeaderSize + 0x1C0), 1);
    if (off)
        s = func_0898854C((char *)(off + (int)g_ArrayHeaderSize), k, 0xE0, Script_Init, 0);
    return s;
}

Actor *Chara_LoadModel(int side, int kind, int id, int slot, int charaId, bool player, int arg6, int arg7, int arg8,
    int num, int variant, bool quiet, bool force, bool alt, bool async)
{
    int mode = 0, flags = 0;
    GameState *gs = &g_GameState;
    char path[0x40];
    char *pp = path;
    Eq *tab[4];
    const char *name = g_CharaNames[id];
    if (alt) {
        flags = 2;
        mode = 0x1000;
    }
    Actor *data = (Actor *)Chara_LoadData(id, mode, num, variant, async);
    Actor *a;
    if (async)
        a = new (1) ActorC;
    else
        a = new ActorC;
    if (a)
        a->async = async;
    if (player) {
        DList_InsertBefore((DListNode *)&g_ActorMgr[side].node, (DListNode *)&a->node);
        DList_InsertBefore((DListNode *)&g_ActorMgr[side].link, (DListNode *)&a->link);
        a->owner = &g_ActorMgr[side];
    }
    a->id = id;
    a->kind = kind;
    a->scriptSlot = kind;
    a->group = side;
    a->flags = 0;
    a->assetFlags = 0;
    a->linkId = slot;
    a->assetFlags |= flags;
    if ((*(int *)&g_GameState.flags) & GAME_DUNGEON)
        Actor_SetDrawDistance(a, 23.0f);
    else
        Actor_SetDrawDistance(a, 16.0f);
    memset(a->name, 0, 0x10);
    if (a->assetFlags & 2)
        sprintf(path, s_chr_s_0000_ex_dat, name);
    else
        sprintf(path, s_chr_s_0000_dat, name);
    CharaData_GetScript((CharacterData *)data, (unsigned int *)&a->script, (unsigned int)path);
    a->script.subCount = 2;
    if (async) {
        a->script.subs = Scripts(a->script.subCount);
    } else
        a->script.subs = __vec_new(0, a->script.subCount, 0xE0, Script_Init);
    for (int i = 0; i < a->script.subCount; i++) {
        a->script.subs[i].owner = &a->script;
        a->script.subs[i].base = (char *)a->script.base;
    }
    a->script.exitCode = 0;
    a->actions = (int *)(a->script.base + ((int *)a->script.base)[0]);
    a->aiStates = (int)a->script.base + ((int *)a->script.base)[1];
    a->rules = (ActorRule *)(a->script.base + ((int *)a->script.base)[2]);
    a->altRules = (ActorRule *)(a->script.base + ((int *)a->script.base)[3]);
    a->settings = (ActorSettings *)((int)a->script.base + ((int *)a->script.base)[4]);
    a->aiParams = (ActorAiParams *)((int)a->script.base + ((int *)a->script.base)[5]);
    tab[0] = (Eq *)((int)a->script.base + ((int *)a->script.base)[6]);
    tab[1] = (Eq *)((int)a->script.base + ((int *)a->script.base)[7]);
    tab[2] = (Eq *)((int)a->script.base + ((int *)a->script.base)[8]);
    tab[3] = (Eq *)((int)a->script.base + ((int *)a->script.base)[9]);
    int st = Area_GetFloor(g_GameState.area);
    {
        int *h = (int *)a->script.base;
        if (!st) {
            a->floorScript = (int)h + h[11];
            h = (int *)a->script.base;
        } else {
            a->floorScript = (int)h + h[12];
            h = (int *)a->script.base;
        }
        int p = h[13];
        a->aiScript = (int)h + p;
    }
    a->f1BA4 = (int)a->script.base + ((int *)a->script.base)[14];
    if (player) {
        Actor_ResetAiScript(a, (const int *)a->floorScript);
        Actor_ResetAiScript(a, (const int *)a->aiScript);
    }
    a->respawnTime = 0;
    a->respawnEvent = -1;
    a->leader = 0;
    a->partner = 0;
    a->charaId = charaId;
    a->data = (void *)arg6;
    Chara_InitParams(a, arg7, (void *)arg6, 0);
    if (player && kind != 0 && kind != 1)
        Chara_InitMp(a);
    Chara_LoadModelFiles((Model *)data, CharaData_GetModelFlags(a->settings, id), 0, player, async);
    if (data->scriptSlot >= 0) {
        if (a->assetFlags & 2)
            sprintf(path, s_chr_s_04d_1d_1d_psp_ex_Im, name, variant, data->scriptSlot, 0);
        else
            sprintf(path, s_chr_s_04d_1d_1d_psp_Im, name, variant, data->scriptSlot, 0);
    } else
        sprintf(path, s_chr_s_04d_psp_Im, name, variant);
    CharaData_GetModel(data, &a->model, (int)path, async);
    a->modelVariant = variant;
    if (player)
        Model_SetScale(&a->model, a->settings->modelScale);
    else {
        Actor_SetScale(a, a->settings->scale);
        Model_SetScale(&a->model, a->settings->scale);
    }
    Model_SetFlags(&a->model, 1);
    a->motionSet = MotionSet_New(&a->model, 8, async);
    if (player)
        a->motionSet->flags |= 4;
    if (data->scriptSlot >= 0) {
        if (a->assetFlags & 2)
            sprintf(path, s_chr_s_0002_d_ex_mob, name, data->scriptSlot);
        else
            sprintf(path, s_chr_s_0002_d_mob, name, data->scriptSlot);
    } else
        sprintf(path, s_chr_s_0002_mob, name);
    int out;
    CharaData_GetMotionPak((CharacterData *)data, 0, &out, (int)path, 0, async);
    MotionSet_SetPak(a->motionSet, 0, out);
    if (a->settings->baseModel == 0)
        MotionSet_SetPak(a->motionSet, 2, CommonUi_GetMotionPak(0));
    else if (a->settings->baseModel == 1)
        MotionSet_SetPak(a->motionSet, 2, CommonUi_GetMotionPak(1));
    bool second = false;
    if (force) {
        if (a->settings->flags & 0x80)
            second = true;
    } else if ((a->settings->flags & 0x80) && Area_UsesMotionPak4())
        second = true;
    if (second) {
        if (data->scriptSlot >= 0)
            sprintf(path, s_chr_s_0005_d_mob, name, data->scriptSlot);
        else
            sprintf(path, s_chr_s_0005_mob, name);
        CharaData_GetMotionPak((CharacterData *)data, 4, &out, (int)path, 0, async);
        MotionSet_SetPak(a->motionSet, 4, out);
    }
    a->variant = num;
    if ((a->settings->flags & 2) && player && a->scriptSlot + 10 < 32) {
        if (alt)
            sprintf(path, s_chr_s_obj_ex_dat, name);
        else
            sprintf(path, s_chr_s_obj_dat, name);
        FieldObj_LoadScript(path, a->scriptSlot + 10);
    }
    if (a->settings->flags & 4) {
        sprintf(path, s_chr_s_0004_tab, name);
        CharaData_GetUvAnimPak((CharacterData *)data, (int *)&a->attachment, (int)path, 0);
        MotionSet_SetUvAnims(a->motionSet, (int)a->attachment);
    }
    if (variant == 2 || variant == 3)
        a->textures = (void *)Chara_LoadTextures(id, num, variant, &a->model, async);
    if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON) || ((*(int *)&g_GameState.flags) & 0x80))
        a->effect = (void *)Shadow_Create(&a->model);
    a->model.position.x = 0.0f;
    a->model.position.y = 0.0f;
    a->model.position.z = 0.0f;
    Mat m;
    Vfpu_Mat4Identity(&m);
    memcpy((Mat *)&a->right, &m, 0x40);
    Model_Update(&a->model);
    if (player) {
        Actor_ClearButtons(a);
        ActorLink *h = &g_ActorMgr[side].node;
        Actor *b = h->next->actor;
        a->owner = b;
        a->nearestTarget = 0;
        Actor_CreateLookPose(a);
        if (!func_08821E40(id))
            Actor_InitLookAt(a);
    } else if (!quiet) {
        if (LookAtNpc_HasParams(id) == 1 && !func_08821E40(id))
            Actor_InitLookAtNpc(a, id);
    }
    if (a->settings->hasHands) {
        Actor_SetHands(a, 0, 0, 0);
        Actor_SetHands(a, 1, 0, 0);
    }
    Model_ShowMesh(&a->model, s_shadowShape, 0);
    Model_ShowMesh(&a->model, s_peafowl_bShape, 0);
    Actor_ShowWeapon(a, 0, 0);
    Actor_ShowWeapon(a, 1, 0);
    Actor_ShowWeapon(a, 2, 0);
    Actor_ShowWeapon(a, 3, 0);
    Actor_ShowWeapon(a, 4, 0);
    Actor_ShowWeapon(a, 5, 0);
    Actor_ShowWeapon(a, 6, 0);
    switch (id) {
    case 0:
    case 1:
        Actor_ShowGlasses(a, 0);
        break;
    }
    if (player) {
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
            Actor_SetHands(a, 0, 1, 0);
            Actor_SetHands(a, 1, 1, 0);
            break;
        }
    }
    Actor_SelectFace(a, 0);
    a->textureSet = (void *)data->script2.frameCode;
    Actor_SetBlinkMode(a, 0);
    Model_GetWorldMatrixById(&a->model, 0x10, &m);
    a->footRestHeight = m.w.y;
    Actor_ShowCheek(a, 0);
    int scene = g_GameState.area;
    if (a->id == 15) {
        if (scene == 0x1F)
            Actor_SelectAnkle(a, 1);
        else
            Actor_SelectAnkle(a, 0);
    } else if (Area_UsesSecondAnkle())
        Actor_SelectAnkle(a, 1);
    else
        Actor_SelectAnkle(a, 0);
    switch (a->settings->baseModel) {
    case 0:
        Model_SetBaseModel(&a->model, (Model *)((char *)&g_CommonModelA));
        break;
    case 1:
        Model_SetBaseModel(&a->model, (Model *)((char *)&g_CommonModelB));
        break;
    }
    a->groundNormal.x = 0.0f;
    a->groundNormal.y = 1.0f;
    a->groundNormal.z = 0.0f;
    for (int i = 0; i < 4; i++) {
        if (tab[i]->texture != -1) {
            int key = Model_GetTexture(&a->model, tab[i]->texture);
            if (key) {
                Eq *e = tab[i];
                PaletteAnim_SetParams(a->paletteAnims + i, e->row, e->start, e->backwards, e->count, e->speed);
                PaletteAnim_SetTexture(&a->paletteAnims[i], (Texture *)key);
                Model_SetFlags(&a->model, 0x1000);
            }
        }
    }
    if (player)
        func_0881F7B8(a);
    if (a->settings->flags & 0x100) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0000_d_fcb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0000_fcb, Chara_GetSlot(id));
        int file = (int)File_Load(buf, 0, 0, -1, 0, 0);
        if (file) {
            a->file = file;
            CharaAnimPaks_Load(&a->animPaks, (void *)file, 0);
            ActorCallback_Set(&a->materialAnimCallback, a, (int)Chara_SetMaterialAnimById);
            a->model.boneListener = &a->materialAnimCallback;
        }
    }
    if (a->settings->flags & 0x200) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0002_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0002_txb, Chara_GetSlot(id));
        ActorTextures_Load(&a->eyeTextures, buf);
    }
    if (a->settings->flags & 0x400) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0003_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0003_txb, Chara_GetSlot(id));
        ActorTextures_Load(&a->mouthTextures, buf);
    }
    if (a->settings->flags & 0x800) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0010_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0010_txb, Chara_GetSlot(id));
        ActorTextures_Load(&a->costumeTextures, buf);
        a->costumeTextures.mode = 0;
    } else if (a->settings->flags & 0x1000) {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0011_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0011_txb, Chara_GetSlot(id));
        ActorTextures_Load(&a->costumeTextures, buf);
        a->costumeTextures.mode = (void *)1;
    }
    if (player && (a->settings->flags & 0x2000))
        Chara_LoadDungeonIcon(a->id, a->variant, (a->assetFlags & 2) != 0, async);
    Actor_InitCostume(a, id, g_Save.costumePart0, g_Save.costumePart1, g_Save.costumePart2, g_Save.glassColor,
        g_Save.legColor, g_Save.accessoryFlags, g_Save.accessoryFlags2);
    Actor_AttachDefaultEffect(a, id, num);
    return a;
}
