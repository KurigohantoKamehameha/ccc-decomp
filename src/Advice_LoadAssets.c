typedef struct {char pad[0x1C];int *mode;} Task;
typedef struct {char pad[0x48];Task *task;} State;
extern char D_089B2B48[1],D_089B2B64[1],D_089B2B84[1];
extern int TexBank_Load(char *,int,void *),LayoutRes_Load(char *,int,int),func_088E5674(char *,int);
extern void *LayoutRes_Get(int,int);
extern void func_088E4E24(void *,float *),func_088E4AE0(void *,int),func_088E4C00(void *,int);
extern Task *func_088E5858(int,void *,int,void *,void *);
void Advice_LoadAssets(State *s)
{
    float pos[4];
    int mode;
    pos[0]=240.0f;pos[1]=136.0f;pos[2]=0.0f;
    TexBank_Load(D_089B2B48,0x10A,0);
    LayoutRes_Load(D_089B2B64,0x46,1);
    mode=0x1E;
    func_088E5674(D_089B2B84,0x1E);
    func_088E4E24(LayoutRes_Get(0x46,1),pos);
    func_088E4AE0(LayoutRes_Get(0x46,1),0x10A);
    func_088E4C00(LayoutRes_Get(0x46,1),11);
    Task *task=func_088E5858(1,LayoutRes_Get(0x46,1),-1,0,0);
    s->task=task;
    *task->mode=mode;
}
