#include "game/character_data.h"

extern "C" {
void File_Free(void *);
void Model_Unload(void *);
void MotionPak_Release(void *);
void UvAnimPak_Release(void *);
void TexBank_Destroy(void *);
void Mem_Free(void *);
void EffectSystem_RemovePack(int);
void Portrait_Free(void *);
void DList_Remove(void *);
void Model_Dtor(void *, int);

void CharaData_Free(struct CharacterData *data)
{
    int i;
    File_Free(data->file);
    Model_Unload(((char *)&data->resource));
    if ((*(void **)&data->f18))
        File_Free((*(void **)&data->f18));
    for (i = 0; i < 8; i++)
        if (((void **)&data->motionPaks)[i])
            MotionPak_Release(((void **)&data->motionPaks)[i]);
    if ((*(void **)&data->uvAnimPak))
        UvAnimPak_Release((*(void **)&data->uvAnimPak));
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
    DList_Remove(((char *)&data->owner));
    if (data) {
        Model_Dtor(((char *)&data->resource), 2);
        Mem_Free(data);
    }
}
}
