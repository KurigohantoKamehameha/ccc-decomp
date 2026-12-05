struct Vec {float x,y,z;int w;};
struct Save {char pad[8];int id;};
extern "C" Save g_Save;
extern "C" Vec D_08A282F0; extern "C" float D_08A28300;
extern "C" void *func_08820CC8(int),*func_0881E868(int);
extern "C" Vec *func_08809AB4(void *);
extern "C" float func_08809580(void *);
extern "C" void func_0881A650(void *,int),func_0881E1C0(void *),func_08814B3C(int);
extern "C" void func_08817A90(void)
{
    int id=g_Save.id;
    if(id!=-1) {
        void *a=func_08820CC8(id);
        if(a) {
            Vec pos;
            Vec *ptr=func_08809AB4(a);
            if(ptr)pos=*ptr;
            D_08A282F0=pos;
            D_08A28300=func_08809580(a);
            func_0881A650(a,1);
            void *entry=func_0881E868(id);
            if(entry){func_0881E1C0(entry);func_08814B3C(id);}
        }
    }
}
