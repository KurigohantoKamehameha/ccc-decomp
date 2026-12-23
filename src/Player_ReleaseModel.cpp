#include "game/save.h"
#include "game/vec.h"

extern "C" Vec3W D_08A282F0; extern "C" float D_08A28300;
extern "C" void *Actor_FindById(int),*CharaData_Find(int);
extern "C" Vec3W *Actor_BackupPos(void *);
extern "C" float Actor_GetYaw(void *);
extern "C" void Chara_ReleaseResources(void *,int),CharaData_Free(void *),CharaPack_ReleaseByCharaId(int);
extern "C" void Player_ReleaseModel(void)
{
    int id=g_Save.f8;
    if(id!=-1) {
        void *a=Actor_FindById(id);
        if(a) {
            Vec3W pos;
            Vec3W *ptr=Actor_BackupPos(a);
            if(ptr)pos=*ptr;
            D_08A282F0=pos;
            D_08A28300=Actor_GetYaw(a);
            Chara_ReleaseResources(a,1);
            void *entry=CharaData_Find(id);
            if(entry){CharaData_Free(entry);CharaPack_ReleaseByCharaId(id);}
        }
    }
}
