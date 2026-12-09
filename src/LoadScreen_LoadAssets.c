extern char D_089B8580[1];
extern char D_089B859C[1];
extern char D_089B85B8[1];
typedef struct {
    unsigned int flags;
    char pad04[0x18];
    unsigned int *animation;
} LoadingMob;

typedef struct {
    char pad00[0x48];
    LoadingMob *mob;
} LoadingScreen;

extern LoadingScreen *D_08A28C78;
extern int LayoutRes_Get();
extern int LayoutRes_Load();
extern void *Mem_New();
extern int Mob_Play();
extern int TexBank_Load();
extern int func_08894054();
extern int func_088940F0();
extern int func_088BA2D0();
extern int func_088E4AE0();
extern int func_088E4C00();
extern int func_088E4E24();
extern int func_088E5674();
extern LoadingMob *func_088E5858(int, unsigned int, int, int, int);

void LoadScreen_LoadAssets(void)

{
    int layoutId;
    void *resource;
    void *memory;
    unsigned int layoutIdForMob;
    LoadingMob *mob;
    float position[4];

    position[0] = 240.0;
    position[1] = 136.0;
    position[2] = 0.0;
    TexBank_Load(D_089B8580, 0x14, 0);
    LayoutRes_Load(D_089B859C, 0x26, (void *)0x1);
    func_088E5674(D_089B85B8, 0x11);
    layoutId = LayoutRes_Get(0x26, 1);
    func_088E4E24(layoutId, position);
    resource = (void *)LayoutRes_Get(0x26, 1);
    func_088E4AE0(resource, 0x14);
    resource = (void *)LayoutRes_Get(0x26, 1);
    func_088E4C00(resource, 0xf);
    resource = (void *)0x0;
    memory = Mem_New(0x54);
    if (memory != (void *)0x0) {
        func_08894054(memory);
        resource = memory;
    }
    D_08A28C78 = resource;
    func_088940F0((int)resource);
    layoutIdForMob = LayoutRes_Get(0x26, 1);
    mob = func_088E5858(1, layoutIdForMob, -1, 0, 0);
    D_08A28C78->mob = mob;
    *D_08A28C78->mob->animation = 0x11;
    D_08A28C78->mob->flags |= 1;
    Mob_Play(D_08A28C78->mob, -1, 0, 0);
    func_088BA2D0(D_08A28C78->mob, 4);
}
