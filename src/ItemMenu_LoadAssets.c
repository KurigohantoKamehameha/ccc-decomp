typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xA80];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer D_08B64FF8;
extern char D_089B73A0[1];
extern char D_089B73C0[1];
extern char D_089B74D0[1];
extern char D_089B747C[1];
extern char D_089B749C[1];
extern char D_089B74B4[1];
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern int TexBank_Load(char *, int, int);
extern int func_088E5674(char *, int);
extern int func_088054F8(char *path, void **data, unsigned int *size);
extern void func_0880562C(AssetBuffer *buffer, void *data, unsigned int size);
extern void func_089A156C(void *, char *, int);
extern void func_089A15AC(void *, int);

void ItemMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        D_08B64FF8.data = 0;
        D_08B64FF8.size = 0;
        if (!LayoutRes_Load(D_089B747C, 0x406, (void *)1) ||
            !func_088E5674(D_089B749C, 0x406) ||
            !TexBank_Load(D_089B74B4, 0x135, 0)) {
            func_089A156C(menu->sequence, D_089B73C0, 0);
        } else {
            func_089A15AC(menu->sequence, 1);
        }
        break;
    case 1:
        if (!func_088054F8(D_089B74D0, &D_08B64FF8.data, &D_08B64FF8.size)) {
            func_089A156C(menu->sequence, D_089B73C0, 0);
        } else {
            func_0880562C(&menu->buffer, D_08B64FF8.data, D_08B64FF8.size);
            func_089A156C(menu->sequence, D_089B73A0, 0);
        }
        break;
    }
}
