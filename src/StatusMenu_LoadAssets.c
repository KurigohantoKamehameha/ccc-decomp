typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xF80];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer D_08B655B8;
extern char D_089BACD0[1];
extern char D_089BACF0[1];
extern char D_089BADF8[1];
extern char D_089BADA4[1];
extern char D_089BADC0[1];
extern char D_089BADDC[1];
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern int TexBank_Load(char *, int, int);
extern int func_088E5674(char *, int);
extern int func_088054F8(char *path, void **data, unsigned int *size);
extern void func_0880562C(AssetBuffer *buffer, void *data, unsigned int size);
extern void func_089A40B0(void *, char *, int);
extern void func_089A40F0(void *, int);
extern void func_08872C54(void);

void StatusMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        D_08B655B8.data = 0;
        D_08B655B8.size = 0;
        func_08872C54();
        if (!LayoutRes_Load(D_089BADA4, 0x407, (void *)1) ||
            !func_088E5674(D_089BADC0, 0x407) ||
            !TexBank_Load(D_089BADDC, 0x136, 0)) {
            func_089A40B0(menu->sequence, D_089BACF0, 0);
        } else {
            func_089A40F0(menu->sequence, 1);
        }
        break;
    case 1:
        if (!func_088054F8(D_089BADF8, &D_08B655B8.data, &D_08B655B8.size)) {
            func_089A40B0(menu->sequence, D_089BACF0, 0);
        } else {
            func_0880562C(&menu->buffer, D_08B655B8.data, D_08B655B8.size);
            func_089A40B0(menu->sequence, D_089BACD0, 0);
        }
        break;
    }
}
