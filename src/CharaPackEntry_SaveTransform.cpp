#include "game/actor_funcs.h"
#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"

void CharaPackEntry_SaveTransform(CharaPackInfo *info)
{
    if (info->obj) {
        Vec3W copy;
        Vec3W *v = (Vec3W *)Actor_BackupPos((Actor *)info->obj);
        if (v)
            copy = *v;
        *(Vec3W *)&info->position = copy;
        v = (Vec3W *)Actor_GetRotation((Actor *)info->obj);
        if (v)
            copy = *v;
        *(Vec3W *)&info->rotation = copy;
    }
}
