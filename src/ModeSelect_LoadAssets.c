typedef struct {
    int field0;
    void *mob;
    char pad8[0x14];
    int *motion;
} Display;

typedef struct {
    char pad[0x48];
    Display *display;
    char pad4C[4];
    char scene[0x60];
    char file[0xC];
    char padBC[0x134];
    int field1F0;
} Menu;

extern const char D_089B7DC8[1], D_089B7DEC[1], D_089B7E10[1], D_089B7E38[1];
extern const char D_089B7E58[1], D_089B7E64[1], D_089B7E70[1];
extern void func_088055E8(void *, const char *);
extern int TexBank_Load(const char *, int, int);
extern void *LayoutRes_Load(const char *, int, int);
extern int func_088E5674(const char *, int);
extern void *LayoutRes_Get(int, int);
extern void func_088E4E24(void *, float *);
extern void func_088E4AE0(void *, int);
extern void func_088E4C00(void *, int);
extern void func_088E4B74(void *, int);
extern Display *func_088E5858(int, void *, int, int, int);
extern void func_0888CDD4(void *);
extern void func_088B8848(void *, int);
extern void func_088B81F8(void *, int);
extern int Mob_FindPart(void *, const char *);
extern void func_088E4B2C(void *, int, int);
extern void func_088E4ED8(void *, int, int, int);

void ModeSelect_LoadAssets(Menu *menu)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    menu->field1F0 = 0;

    func_088055E8(menu->file, D_089B7DC8);
    TexBank_Load(D_089B7DEC, 0x105, 0);
    LayoutRes_Load(D_089B7E10, 0x4B, 1);
    int motion = 0x22;
    func_088E5674(D_089B7E38, 0x22);
    func_088E4E24(LayoutRes_Get(0x4B, 1), position);
    func_088E4AE0(LayoutRes_Get(0x4B, 1), 0x105);
    func_088E4C00(LayoutRes_Get(0x4B, 1), 0xB);
    func_088E4B74(LayoutRes_Get(0x4B, 1), 0x200);
    void *layout = LayoutRes_Get(0x4B, 1);
    menu->display = func_088E5858(1, layout, -1, 0, 0);
    *menu->display->motion = motion;

    void *scene = menu->scene;
    func_0888CDD4(scene);
    func_088B8848(scene, 0xB);
    func_088B81F8(scene, 0);

    int part = Mob_FindPart(menu->display->mob, D_089B7E58);
    if (part != -1) {
        func_088E4B2C(menu->display->mob, part, 0x134);
        func_088E4ED8(menu->display->mob, part, 0, 0x134000C);
    }
    part = Mob_FindPart(menu->display->mob, D_089B7E64);
    if (part != -1) {
        func_088E4B2C(menu->display->mob, part, 0x134);
        func_088E4ED8(menu->display->mob, part, 0, 0x134000C);
    }
    part = Mob_FindPart(menu->display->mob, D_089B7E70);
    if (part != -1) {
        func_088E4B2C(menu->display->mob, part, 0x134);
        func_088E4ED8(menu->display->mob, part, 0, 0x1340011);
    }
}
