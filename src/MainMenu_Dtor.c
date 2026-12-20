extern void func_089A1740(void *,int),func_0880559C(void *,int),func_08878D38(void *,int),func_088B94F8(void *,int),Layout_Delete(void *,int),LayoutSet_Dtor(void *,int),Mem_Free(void *);
extern void __vec_delete(void *,int,int,void (*)(void *,int),int,int);
void MainMenu_Dtor(char *s,int flags)
{
    if(s) {
        func_089A1740(s+0x4B4,2);
        void *base=s+0x120;
        if(base) {
            func_0880559C(s+0x480,2);
            __vec_delete(s+0x3C0,3,0x40,func_08878D38,0,0);
            func_088B94F8(s+0x370,2);func_088B94F8(s+0x320,2);func_088B94F8(s+0x2D0,2);
            __vec_delete(s+0x1E0,3,0x50,func_088B94F8,0,0);
            Layout_Delete(s+0x180,2);Layout_Delete(base,2);
        }
        LayoutSet_Dtor(s,2);
        if(flags&1)Mem_Free(s);
    }
}
