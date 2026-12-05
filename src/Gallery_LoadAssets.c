typedef struct {void *a,*b;} Assets;
extern Assets D_08B64F98;
extern char D_089B6194[1],D_089B61B8[1],D_089B61DC[1],D_089B6200[1],D_089B5398[1],D_089B5350[1];
extern int LayoutRes_Load(char *,int,int),func_088E5674(char *,int),TexBank_Load(char *,int,void *),func_088054F8(char *,void **,void **);
extern void func_089A0C98(void *,char *,void *),func_0880562C(void *,void *,void *);
void Gallery_LoadAssets(char *s)
{
    Assets *a=&D_08B64F98;
    D_08B64F98.a=0;a->b=0;
    int loaded=LayoutRes_Load(D_089B6194,0x448,1);
    void *task=s+0x100;
    if(!loaded || !func_088E5674(D_089B61B8,0x447) || !TexBank_Load(D_089B61DC,0x2EE,0))
        func_089A0C98(task,D_089B5398,0);
    if(!func_088054F8(D_089B6200,&a->a,&a->b))
        func_089A0C98(task,D_089B5398,0);
    func_0880562C(s+0x1C4,D_08B64F98.a,a->b);
    func_089A0C98(task,D_089B5350,0);
}
