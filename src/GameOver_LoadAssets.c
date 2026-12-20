extern char D_089B62B0[1];
extern char D_089B62D0[1];
extern char D_089B62F0[1];
extern char D_089B6314[1];
extern void *D_08A289A8;
extern int D_08A289AC;

extern void *LayoutRes_Get(int id, int mode);
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern void *Mem_New(unsigned int size);
extern int TexBank_Load(void *path, int id, int mode);
extern void GameOver_Ctor(void *state);
extern void GameOver_SetupLayout(void *state);
extern void func_088E4AE0(void *layout, int texture);
extern void func_088E4C00(void *layout, int id);
extern void func_088E4E24(void *layout, const float *position);
extern void func_088E5674(char *path, int id);

void GameOver_LoadAssets(void)
{
    void *layout;
    void *state;
    void *memory;
    float position[4];

    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;

    TexBank_Load(D_089B62B0, 0x114, 0);
    LayoutRes_Load(D_089B62D0, 0x3D, (void *)1);
    LayoutRes_Load(D_089B62F0, 0x3E, (void *)1);
    func_088E5674(D_089B6314, 0x1A);

    layout = LayoutRes_Get(0x3D, 1);
    func_088E4E24(layout, position);
    layout = LayoutRes_Get(0x3D, 1);
    func_088E4AE0(layout, 0x114);
    layout = LayoutRes_Get(0x3D, 1);
    func_088E4C00(layout, 0xB);

    layout = LayoutRes_Get(0x3E, 1);
    func_088E4E24(layout, position);
    layout = LayoutRes_Get(0x3E, 1);
    func_088E4AE0(layout, 0x114);
    layout = LayoutRes_Get(0x3E, 1);
    func_088E4C00(layout, 0xB);

    state = 0;
    memory = Mem_New(0x1B0);
    if (memory != 0) {
        GameOver_Ctor(memory);
        state = memory;
    }
    D_08A289A8 = state;
    GameOver_SetupLayout(state);
    D_08A289AC = 1;
}
