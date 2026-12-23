#include "game/save.h"
#include "game/vec.h"

extern "C" Vec3W D_08A282F0; extern "C" float D_08A28300;
extern "C" void *Actor_FindById(int),*CharaData_Find(int);
extern "C" Vec3W *Actor_BackupPos(void *);
extern "C" float Actor_GetYaw(void *);
extern "C" void Chara_ReleaseResources(void *,int),func_0881E1C0(void *),func_08814B3C(int);
extern "C" void func_08817A90(void)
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
            if(entry){func_0881E1C0(entry);func_08814B3C(id);}
        }
    }
}
