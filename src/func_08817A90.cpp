struct Vec {float x,y,z;int w;};
struct Save {char pad[8];int id;};
extern "C" Save g_Save;
extern "C" Vec D_08A282F0; extern "C" float D_08A28300;
extern "C" void *Actor_FindById(int),*CharaData_Find(int);
extern "C" Vec *Actor_BackupPos(void *);
extern "C" float Actor_GetYaw(void *);
extern "C" void Chara_ReleaseResources(void *,int),func_0881E1C0(void *),func_08814B3C(int);
extern "C" void func_08817A90(void)
{
    int id=g_Save.id;
    if(id!=-1) {
        void *a=Actor_FindById(id);
        if(a) {
            Vec pos;
            Vec *ptr=Actor_BackupPos(a);
            if(ptr)pos=*ptr;
            D_08A282F0=pos;
            D_08A28300=Actor_GetYaw(a);
            Chara_ReleaseResources(a,1);
            void *entry=CharaData_Find(id);
            if(entry){func_0881E1C0(entry);func_08814B3C(id);}
        }
    }
}
