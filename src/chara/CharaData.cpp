#include "game/area_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_data_globals.h"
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
#include "game/uv_anim_pak_funcs.h"
#include "game/tex_bank_funcs.h"

int CharaData_GetModelFlags(ActorSettings *actorSettings, int arg1)
{
    int *arg0 = (int *)actorSettings;
    int temp_a0;
    int temp_a0_2;
    int temp_a1;
    int var_s1;
    int var_s1_2;

    temp_a0 = *arg0;
    var_s1_2 = 0;
    if (temp_a0 & 1) {
        var_s1_2 = 1;
    }
    if (temp_a0 & 4) {
        var_s1_2 |= 8;
    }
    if (temp_a0 & 0x10) {
        var_s1_2 |= 0x10;
    }
    if (temp_a0 & 0x20) {
        var_s1_2 |= 0x20;
    }
    temp_a1 = temp_a0 & 0x200;
    if (temp_a1 != 0) {
        var_s1_2 |= 0x400;
    }
    temp_a0_2 = temp_a0 & 0x400;
    if (temp_a0_2 != 0) {
        var_s1_2 |= 0x800;
    }
    var_s1 = var_s1_2 | 0x200;
    if ((Area_UsesMotionPak4() != 0) && (*arg0 & 0x80)) {
        var_s1 |= 0x100;
    }
    return var_s1;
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
    if ((*(void **)&data->f18))
        File_Free((*(void **)&data->f18));
    for (i = 0; i < 8; i++)
        if (((void **)&data->motionPaks)[i])
            MotionPak_Release((MotionPak *)(((void **)&data->motionPaks)[i]));
    if ((*(void **)&data->uvAnimPak))
        UvAnimPak_Release((UvAnimPak *)(*(void **)&data->uvAnimPak));
    if (!(data->flags & 4)) {
        if ((*(void **)&data->texBank)) {
            TexBank_Destroy((TexBankEntry *)(*(void **)&data->texBank));
            Mem_Free((*(void **)&data->texBank));
        }
        if (data->effectPack) {
            EffectSystem_RemovePack(data->effectPack);
            File_Free((void *)data->effectPack);
        }
    }
    if (data->flags & 0x80)
        Portrait_Free((*(void **)&data->id));
    DList_Remove((DListNode *)&data->owner);
    if (data) {
        Model_Dtor((Model *)&data->resource, 2);
        Mem_Free(data);
    }
}

struct CharacterData;

CharacterData *CharaData_Find(int k)
{
    for (DListNode *node = g_CharaDataList.next; node != &g_CharaDataList; node = node->next) {
        int *d = (int *)node->data;
        if (*d == k)
            return (CharacterData *)d;
    }
    return 0;
}

#define NULL 0

void *CharaData_FindExact(int arg0, int arg1, int arg2)
{
    void *temp_v0;
    void *var_a3;

    var_a3 = (*(void **)((char *)(&g_CharaDataList) + 4));
    if (var_a3 != &g_CharaDataList) {
    loop_1:
        temp_v0 = (*(void **)((char *)var_a3 + 0));
        if (((*(int *)((char *)temp_v0 + 0)) != arg0) || ((*(int *)((char *)temp_v0 + 0xC)) != arg2) ||
            ((*(int *)((char *)temp_v0 + 0x10)) != arg1)) {
            var_a3 = (*(void **)((char *)var_a3 + 4));
            if (var_a3 == &g_CharaDataList) {
                return NULL;
            }
            goto loop_1;
        }
        return temp_v0;
    }
    return NULL;
}

unsigned int CharaData_GetScript(CharacterData *data, unsigned int *param_2, unsigned int path)
{
    unsigned char new_var;
    if (data == 0) {
        Script_LoadFile((Script *)param_2, (const char *)path);
        return 1;
    }
    new_var = (!path) && (!path);
    if (new_var && (!(path & 0xFFFFu))) {
    }
    Script_AttachFile((Script *)param_2, (int *)data->file);
    *param_2 = 2 | (*param_2);
    return 1;
}

int CharaData_GetMotionPak(CharacterData *data, int i, int *out, int name, unsigned char flag, unsigned char pooled)
{
    int r = 1;
    if (data && !flag && data->motionPaks[i]) {
        *out = (int)MotionPak_AddRef((MotionPak *)data->motionPaks[i]);
        return r;
    }
    *out = (int)MotionPak_Load((const char *)name, pooled);
    return r;
}

int CharaData_GetUvAnimPak(CharacterData *data, int *out, int name, unsigned char flag)
{
    int r = 1;
    if (data && !flag && data->uvAnimPak) {
        *out = (int)UvAnimPak_AddRef((UvAnimPak *)data->uvAnimPak);
        return r;
    }
    *out = (int)UvAnimPak_Load((const char *)name, 0);
    return r;
}

void CharaData_ReleaseModel(CharacterData *characterData, int a)
{
    Model_Unload((Model *)a);
}

void CharaData_ReleaseMotionPak(CharacterData *characterData, int a, int arg2)
{
    MotionPak_Release((MotionPak *)a);
}

void CharaData_ReleaseUvAnimPak(CharacterData *characterData, int a)
{
    UvAnimPak_Release((UvAnimPak *)a);
}
