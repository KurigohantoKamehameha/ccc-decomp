#include "game/vec.h"
#include "game/chara_pack_entry.h"
extern "C" Vec3W *Actor_BackupPos(void *),*Actor_GetRotation(void *);
extern "C" void CharaPackEntry_SaveTransform(CharaPackInfo *info)
{
    if(info->obj) {
        Vec3W copy;
        Vec3W *v=Actor_BackupPos(info->obj);
        if(v)copy=*v;
        (*(Vec3W *)&info->position)=copy;
        v=Actor_GetRotation(info->obj);
        if(v)copy=*v;
        (*(Vec3W *)&info->rotation)=copy;
    }
}
