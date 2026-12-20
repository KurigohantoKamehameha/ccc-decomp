typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0x850];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer D_08B654F8;
extern char D_089B8630[1];
extern char D_089B8650[1];
extern char D_089B87D8[1];
extern char D_089B8748[1];
extern char D_089B8764[1];
extern char D_089B8780[1];
extern char D_089B879C[1];
extern char D_089B87B8[1];
extern void *LayoutRes_Load(void *path, int id, void *mode);
extern int TexBank_Load(char *, int, int);
extern int ResTable_Add(char *, int);
extern int FileRef_Load(char *path, void **data, unsigned int *size);
extern void FileRef_Set(AssetBuffer *buffer, void *data, unsigned int size);
extern void func_089A264C(void *, char *, int);
extern void func_089A268C(void *, int);

void OptionMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        D_08B654F8.data = 0;
        D_08B654F8.size = 0;
        if (!LayoutRes_Load(D_089B8748, 0x415, (void *)1) ||
            !LayoutRes_Load(D_089B8764, 0x416, (void *)1) ||
            !ResTable_Add(D_089B8780, 0x415) ||
            !ResTable_Add(D_089B879C, 0x416) ||
            !TexBank_Load(D_089B87B8, 0x13B, 0)) {
            func_089A264C(menu->sequence, D_089B8650, 0);
        } else {
            func_089A268C(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089B87D8, &D_08B654F8.data, &D_08B654F8.size)) {
            func_089A264C(menu->sequence, D_089B8650, 0);
        } else {
            FileRef_Set(&menu->buffer, D_08B654F8.data, D_08B654F8.size);
            func_089A264C(menu->sequence, D_089B8630, 0);
        }
        break;
    }
}
