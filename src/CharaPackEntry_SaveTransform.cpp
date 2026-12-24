#include "game/vec.h"
#include "game/chara_pack_entry.h"
extern "C" Vec3W *Actor_BackupPos(void *),*Actor_GetRotation(void *);
extern "C" void CharaPackEntry_SaveTransform(CharaPackInfo *s)
{
    if(s->obj) {
        Vec3W copy;
        Vec3W *v=Actor_BackupPos(s->obj);
        if(v)copy=*v;
        (*(Vec3W *)&s->position)=copy;
        v=Actor_GetRotation(s->obj);
        if(v)copy=*v;
        (*(Vec3W *)&s->rotation)=copy;
    }
}
