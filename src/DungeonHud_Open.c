extern char D_089BBC88[1];
extern char D_089BBCA4[1];
extern char D_089BBCC4[1];
extern char D_089BBCE4[1];
extern char D_089BBD08[1];
extern char D_089BBD2C[1];
extern void *g_DungeonHud;

extern void *LayoutRes_Get(int id, int mode);
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern void *Mem_New(unsigned int size);
extern int TexBank_Load(void *path, int id, int mode);
extern void DungeonHud_Ctor(void *hud);
extern void DungeonHud_SetupLayout(void *hud);
extern void func_088E4AE0(void *layout, int texture);
extern void func_088E4C00(void *layout, int id);
extern void func_088E4E24(void *layout, const float *position);
extern void func_088E5674(char *path, int id);

void DungeonHud_Open(void)
{
    void *layout;
    void *hud;
    void *memory;
    float position[4];

    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;

    TexBank_Load(D_089BBC88, 0x19, 0);
    TexBank_Load(D_089BBCA4, 0x1C, 0);
    TexBank_Load(D_089BBCC4, 0x116, 0);
    LayoutRes_Load(D_089BBCE4, 0x29, (void *)1);
    LayoutRes_Load(D_089BBD08, 0x2A, (void *)1);
    func_088E5674(D_089BBD2C, 0x14);

    layout = LayoutRes_Get(0x29, 1);
    func_088E4E24(layout, position);
    layout = LayoutRes_Get(0x29, 1);
    func_088E4AE0(layout, 0x19);
    layout = LayoutRes_Get(0x29, 1);
    func_088E4C00(layout, 6);

    layout = LayoutRes_Get(0x2A, 1);
    func_088E4E24(layout, position);
    layout = LayoutRes_Get(0x2A, 1);
    func_088E4AE0(layout, 0x19);
    layout = LayoutRes_Get(0x2A, 1);
    func_088E4C00(layout, 5);

    hud = 0;
    memory = Mem_New(0x2740);
    if (memory != 0) {
        DungeonHud_Ctor(memory);
        hud = memory;
    }
    g_DungeonHud = hud;
    DungeonHud_SetupLayout(hud);
}
