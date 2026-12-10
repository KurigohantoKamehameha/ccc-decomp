typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xB0];
    char sequence[0x10];
    int step;
    char gap[8];
    AssetBuffer buffer;
} Menu;

extern AssetBuffer D_08B65590;
extern char D_089BA230[1];
extern char D_089BA250[1];
extern char D_089BA2D8[1];
extern char D_089BA26C[1];
extern char D_089BA290[1];
extern char D_089BA2B4[1];
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern int TexBank_Load(char *, int, int);
extern int func_088E5674(char *, int);
extern int func_088054F8(char *path, void **data, unsigned int *size);
extern void func_0880562C(AssetBuffer *buffer, void *data, unsigned int size);
extern void func_089A38A8(void *, char *, int);
extern void func_089A38E8(void *, int);
extern int func_088B988C(int);

void SvtSelect_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        D_08B65590.data = 0;
        D_08B65590.size = 0;
        if (!LayoutRes_Load(D_089BA26C, 0x402, (void *)1) ||
            !func_088E5674(D_089BA290, 0x400) ||
            !TexBank_Load(D_089BA2B4, 0x296, 0)) {
            func_089A38A8(menu->sequence, D_089BA250, 0);
        } else {
            if (!func_088B988C(0x402)) {
                func_089A38A8(menu->sequence, D_089BA250, 0);
                return;
            }
            func_089A38E8(menu->sequence, 1);
        }
        break;
    case 1:
        if (!func_088054F8(D_089BA2D8, &D_08B65590.data, &D_08B65590.size)) {
            func_089A38A8(menu->sequence, D_089BA250, 0);
        } else {
            func_0880562C(&menu->buffer, D_08B65590.data, D_08B65590.size);
            func_089A38A8(menu->sequence, D_089BA230, 0);
        }
        break;
    }
}
