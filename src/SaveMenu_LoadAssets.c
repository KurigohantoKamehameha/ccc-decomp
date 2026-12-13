typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    const char *layout;
    const char *motion;
    const char *textures;
} MenuFiles;

typedef struct {
    char pad[0x140];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
    char pad160[0x148];
    int mode;
} Menu;

extern AssetBuffer D_08B65530;
extern MenuFiles D_08A28DA0, D_08A28DAC;
extern const char D_089B8EC8[1], D_089B8EA8[1], D_089B9044[1];
extern int func_0889B788(Menu *);
extern void *LayoutRes_Load(const char *, int, int);
extern int func_088E5674(const char *, int);
extern int TexBank_Load(const char *, int, int);
extern int func_088054F8(const char *, void **, unsigned int *);
extern void func_0880562C(AssetBuffer *, void *, unsigned int);
extern void func_089A2DD0(void *, const char *, int);
extern void func_089A2E10(void *, int);

void SaveMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0: {
        D_08B65530.data = 0;
        D_08B65530.size = 0;
        const char *layout = D_08A28DA0.layout;
        const char *motion = D_08A28DA0.motion;
        const char *textures = D_08A28DA0.textures;
        menu->mode = 4;
        if (func_0889B788(menu)) {
            layout = D_08A28DAC.layout;
            motion = D_08A28DAC.motion;
            textures = D_08A28DAC.textures;
            menu->mode = 1;
        }
        if (!LayoutRes_Load(layout, 0x405, 1) ||
            !func_088E5674(motion, 0x405) ||
            !TexBank_Load(textures, 0x133, 0)) {
            func_089A2DD0(menu->sequence, D_089B8EC8, 0);
        } else {
            func_089A2E10(menu->sequence, 1);
        }
        break;
    }
    case 1:
        if (!func_088054F8(D_089B9044, &D_08B65530.data, &D_08B65530.size)) {
            func_089A2DD0(menu->sequence, D_089B8EC8, 0);
        } else {
            func_0880562C(&menu->buffer, D_08B65530.data, D_08B65530.size);
            func_089A2DD0(menu->sequence, D_089B8EA8, 0);
        }
        break;
    }
}
