struct Vec4 {
    float x, y, z;
    int w;
};
struct Camera {
    char pad0[0x330];
    Vec4 near;
    Vec4 far;
};
struct Shop {
    char pad0[0x34];
    unsigned char dead;
    char pad35[0x2B];
    int mob0;
    int mob1;
};
extern "C" Shop *D_08A291F8;
extern "C" Camera *D_08A27468;
extern "C" void *g_Sound;
extern "C" int D_08A29208;
extern "C" int D_08A29200;
extern "C" int D_08A29204;
extern "C" void func_0882FBE0(Camera *, int, int);
extern "C" void func_08912538(void *);
extern "C" int func_089564A4(void);
extern "C" void func_089564D0(void);
extern "C" void func_0895668C(void);
extern "C" void File_Free(int);
extern "C" void func_0880555C(int *);
extern "C" void LayoutRes_Unload(int);
extern "C" void TexBank_Free(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E59CC(int);
extern "C" void func_0896C324(int);

extern "C" void func_088B4A94(void)
{
    if (!D_08A291F8) return;
    func_0882FBE0(D_08A27468, 1, 0);
    Vec4 v;
    v.x = 0.0f;
    v.y = 100000.0f;
    v.z = 10.0f;
    D_08A27468->far = v;
    v.x = 0.0f;
    v.y = 10000.0f;
    v.z = 0.0f;
    D_08A27468->near = v;
    func_08912538(g_Sound);
    if (func_089564A4()) func_089564D0();
    if (D_08A29208) {
        func_0895668C();
        File_Free(D_08A29208);
        D_08A29208 = 0;
    }
    func_0880555C(&D_08A29200);
    D_08A29200 = 0;
    D_08A29204 = 0;
    LayoutRes_Unload(0x43);
    LayoutRes_Unload(0x42);
    TexBank_Free(0x10E);
    func_088E5754(0x1B);
    func_088E59CC(D_08A291F8->mob0);
    func_088E59CC(D_08A291F8->mob1);
    D_08A291F8->dead = 1;
    D_08A291F8 = 0;
    func_0896C324(0);
}
