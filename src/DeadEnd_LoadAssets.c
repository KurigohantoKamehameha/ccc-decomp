typedef struct {
    char pad00[0x10];
    int step;
} Sequence;

typedef struct StateHandler StateHandler;

typedef struct __attribute__((aligned(16))) {
    float x;
    float y;
} Position;

typedef struct {
    Position position;
    char pad10[0x10];
    unsigned int color;
    int visible;
    char pad28[0x10];
    int enabled;
    char pad3C[0x14];
} Surface;

typedef struct {
    char pad00[0x50];
    Surface surface;
    Sequence sequence;
    unsigned char waiting;
    char padB5[3];
    int alpha;
    int fadeFrames;
    int reason;
} Menu;

extern const StateHandler D_089B4CC0;
extern const StateHandler D_089B4CD8;
extern void func_089A045C(Sequence *, const StateHandler *, unsigned char);
extern void func_089A049C(Sequence *, int);
extern const char D_089B4CF0[1];
extern const char D_089B4D10[1];
extern const char D_089B4D30[1];
extern const char D_089B4D50[1];
extern const char D_089B4D6C[1];
extern int TexBank_Load(const char *, int, int);
extern void Surface_SetResource(Surface *, int);

void DeadEnd_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        const char *paths[5] = { D_089B4CF0, D_089B4D10, D_089B4D30, D_089B4D50, D_089B4D6C };
        int reason = menu->reason;
        if (reason < 0) {
            reason = 0;
        } else if ((unsigned int)reason >= 5) {
            reason = 4;
        }
        if (!TexBank_Load(paths[reason], 0x193, 0)) {
            func_089A045C(&menu->sequence, &D_089B4CD8, 0);
        }
        func_089A049C(&menu->sequence, 1);
        break;
    }
    case 1: {
        Position origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        menu->surface.position = origin;
        Surface_SetResource(&menu->surface, 0x1930000);
        menu->surface.color = 0xFFFFFFFFu;
        menu->surface.color &= 0x00FFFFFFu;
        menu->surface.enabled = 1;
        menu->surface.visible = 1;
        func_089A045C(&menu->sequence, &D_089B4CC0, 0);
        break;
    }
    }
}
