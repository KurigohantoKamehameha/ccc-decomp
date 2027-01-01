#include "game/ref.h"
#include "game/addr.h"
#include "game/motion_pak_funcs.h"
#include "game/chara_data_flags.h"
#include "game/actor.h"
#include "game/area_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_data_globals.h"
#include "game/chara_flag.h"
#include "game/chara_flag_funcs.h"
#include "game/chara_flag_globals.h"
#include "game/character_data.h"
#include "game/d_list_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/portrait_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/uv_anim_pak_funcs.h"

int CharaData_GetModelFlags(ActorSettings *actorSettings, int unused)
{
    int flags = 0;
    if (actorSettings->flags & ACTOR_SETTING_MOTION_PAK)
        flags = 1;
    if (actorSettings->flags & ACTOR_SETTING_UV_ANIM)
        flags |= CHARA_DATA_UV_ANIM;
    if (actorSettings->flags & ACTOR_SETTING_TEXTURE_SET)
        flags |= CHARA_DATA_TEXTURE_SET;
    if (actorSettings->flags & ACTOR_SETTING_EFFECT_PACK)
        flags |= CHARA_DATA_EFFECT_PACK;
    if (actorSettings->flags & ACTOR_SETTING_EYE_TEXTURES)
        flags |= CHARA_DATA_EYE_TEXTURES;
    if (actorSettings->flags & ACTOR_SETTING_MOUTH_TEXTURES)
        flags |= CHARA_DATA_MOUTH_TEXTURES;
    flags |= CHARA_DATA_SOUND;
    if (Area_UsesMotionPak4() && (actorSettings->flags & ACTOR_SETTING_SECOND_MOTION_PAK))
        flags |= CHARA_DATA_SECOND_MOTION_PAK;
    return flags;
}

void CharaData_InitList(void)
{
    DList_Init(&g_CharaDataList);
}

void CharaData_Free(CharacterData *data)
{
    int i;
    File_Free(data->file);
    Model_Unload((Model *)&data->resource);
    if (data->f18)
        File_Free((*(REF(void) *)&data->f18));
    for (i = 0; i < 8; i++)
        if (((REF(void) *)&data->motionPaks)[i])
            MotionPak_Release((MotionPak *)(((REF(void) *)&data->motionPaks)[i]));
    if (data->uvAnimPak)
        UvAnimPak_Release((UvAnimPak *)data->uvAnimPak);
    if (!(data->flags & CHARA_DATA_SHARES_PAKS)) {
        if (data->texBank) {
            TexBank_Destroy((TexBankEntry *)data->texBank);
            Mem_Free(data->texBank);
        }
        if (data->effectPack) {
            EffectSystem_RemovePack(data->effectPack);
            File_Free((void *)AS_POINTER(data->effectPack));
        }
    }
    if (data->flags & CHARA_DATA_PORTRAIT_LOADED)
        Portrait_Free((*(REF(void) *)&data->id));
    DList_Remove(&data->node);
    if (data) {
        Model_Dtor((Model *)&data->resource, 2);
        Mem_Free(data);
    }
}

struct CharacterData;

CharacterData *CharaData_Find(int k)
{
    for (DListNode *node = g_CharaDataList.next; node != &g_CharaDataList; node = node->next) {
        int *data = (int *)node->data;
        if (*data == k)
            return (CharacterData *)data;
    }
    return 0;
}

#define NULL 0

void *CharaData_FindExact(int id, int costume, int variant)
{
    for (DListNode *node = g_CharaDataList.next; node != &g_CharaDataList; node = node->next) {
        CharacterData *data = (CharacterData *)node->data;
        if (data->id == id && data->variant == variant && data->costume == costume)
            return data;
    }
    return 0;
}

unsigned int CharaData_GetScript(CharacterData *data, unsigned int *script, UAddr path)
{
    unsigned char noPath;
    if (data == 0) {
        Script_LoadFile((Script *)script, (const char *)path);
        return 1;
    }
    noPath = (!path) && (!path);
    if (noPath && (!(path & 0xFFFFu))) {
    }
    Script_AttachFile((Script *)script, (int *)data->file);
    *script = 2 | (*script);
    return 1;
}

int CharaData_GetMotionPak(CharacterData *data, int i, int *out, Addr name, bool force, bool pooled)
{
    int r = 1;
    if (data && !force && data->motionPaks[i]) {
        *out = (Addr)MotionPak_AddRef((MotionPak *)data->motionPaks[i]);
        return r;
    }
    *out = (Addr)MotionPak_Load((const char *)name, pooled);
    return r;
}

int CharaData_GetUvAnimPak(CharacterData *data, int *out, Addr name, unsigned char forceNew)
{
    int found = 1;
    if (data && !forceNew && data->uvAnimPak) {
        *out = (Addr)UvAnimPak_AddRef((UvAnimPak *)data->uvAnimPak);
        return found;
    }
    *out = (Addr)UvAnimPak_Load((const char *)name, 0);
    return found;
}

void CharaData_ReleaseModel(CharacterData *characterData, Addr model)
{
    Model_Unload((Model *)model);
}

void CharaData_ReleaseMotionPak(CharacterData *data, MotionPak *pak, int unused)
{
    MotionPak_Release(pak);
}

void CharaData_ReleaseUvAnimPak(CharacterData *characterData, Addr pak)
{
    UvAnimPak_Release((UvAnimPak *)pak);
}

void CharaData_FreeAll(void)
{
    DListNode *node;
    for (node = g_CharaDataList.next; node != &g_CharaDataList;) {
        CharacterData *data = (CharacterData *)node->data;
        DListNode *next = data->node.next;
        CharaData_Free(data);
        node = next;
    }
}

int CharaData_GetModel(CharacterData *data, Model *model, Addr path, int tagged)
{
    unsigned char tag = tagged;
    if (data) {
        Model_InitFrom(model, (Model *)data->resource, 8, tag);
        return 1;
    }
    Model_Load((unsigned int *)model, path, 0, tag);
    return 1;
}

void *CharaFlag_Find(int id)
{
    int i;
    if (g_CharaFlagTbl) {
        for (i = 0; i < (*(int *)&g_CharaFlagCount); i++) {
            if (g_CharaFlagTbl[i].id == id)
                return &g_CharaFlagTbl[i];
        }
    }
    return 0;
}
