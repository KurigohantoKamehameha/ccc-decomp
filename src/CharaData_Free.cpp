#include "game/character_data.h"
#include "game/chara_data_funcs.h"
#include "game/d_list_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/portrait_funcs.h"
#include "game/uv_anim_pak_funcs.h"

extern "C" {
void TexBank_Destroy(void *);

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
            TexBank_Destroy((*(void **)&data->texBank));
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
}
