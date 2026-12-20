extern char D_089BCAA8[1];
extern char D_089BCAC4[1];
extern int D_08A29520;
extern int func_08805438(char *path);
extern void *LayoutRes_Get(int id, int mode);
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern void func_088E4AE0(void *layout, int texture);
extern void func_088E4B74(void *layout, int flags);
extern void func_088E4C00(void *layout, int id);
extern void func_088E4E24(void *layout, const float *position);
void Select_LoadAssets(void)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    D_08A29520 = func_08805438(D_089BCAA8);
    LayoutRes_Load(D_089BCAC4, 0x33, (void *)1);
    func_088E4E24(LayoutRes_Get(0x33, 1), position);
    func_088E4AE0(LayoutRes_Get(0x33, 1), 0x112);
    func_088E4C00(LayoutRes_Get(0x33, 1), 0);
    func_088E4B74(LayoutRes_Get(0x33, 1), 0x200);
}
