typedef struct __attribute__((aligned(16))) {
    float x, y, z;
    int w;
} Vec967;
typedef struct {
    int pad0[0x12];
    int f48;
    int pad4C[0xCD];
    Vec967 f380;
    float f390;
    float f394;
    float f398;
    float f39C;
    int pad3A0[2];
    float f3A8;
    float f3AC;
    int pad3B0[3];
    int f3BC;
} Cam967;
typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
} Data967;
extern struct {
    int f0;
    int f4;
} g_GameState;
extern Data967 *D_08B64370;
extern Cam967 *D_08A27468;
void func_0882C544(float, Cam967 *);
void *Actor_FindByKind(int);
float func_08809580(void *);
void func_0882E114(Cam967 *, float);
void func_08967AF0(int *obj) {
    Vec967 rot;
    void *actor;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (g_GameState.f4 & 0x40) {
        D_08A27468->f394 = D_08A27468->f390 = D_08B64370->f14;
        D_08A27468->f398 = D_08B64370->f18;
        D_08A27468->f39C = D_08B64370->f1C;
        func_0882C544(D_08B64370->f24 * 0.017453292f, D_08A27468);
    } else {
        D_08A27468->f394 = D_08A27468->f390 = D_08B64370->f0;
        D_08A27468->f398 = D_08B64370->f4;
        D_08A27468->f39C = D_08B64370->f8;
        func_0882C544(D_08B64370->f10 * 0.017453292f, D_08A27468);
    }
    D_08A27468->f3BC = 0;
    D_08A27468->f48 |= 0x20;
    D_08A27468->f3A8 = 0.0f;
    D_08A27468->f3AC = 360.0f;
    D_08A27468->f48 |= 0x20;
    actor = Actor_FindByKind(0);
    if (actor) {
        rot.y = func_08809580(actor) + 3.1415927f;
    }
    D_08A27468->f380 = rot;
    func_0882E114(D_08A27468, 0.0f);
    D_08A27468->f48 = 2;
    obj[0x6C / 4] = 0;
}
