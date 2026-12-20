typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;

extern void *LayoutRes_Load(const char *, int, int);
extern int ResTable_Add(const char *, int);
extern int TexBank_Load(const char *, int, int);

typedef struct {
    char pad[0x8EC];
    AssetSequence sequence;
    char pad900[0x1C];
    AssetBuffer buffer;
} Menu;

extern const char D_089B50A8[1];
extern AssetBuffer D_08B64F88;
extern void FileRef_Set(AssetBuffer *, void *, unsigned int);
extern int FileRef_Load(const char *, void **, unsigned int *);
extern const char D_089B5048[1];
extern const char D_089B506C[1];
extern const char D_089B5088[1];
extern const StateHandler D_089B4F40;
extern const StateHandler D_089B4F30;
extern int Task_SetState(AssetSequence *, const StateHandler *, unsigned char);
extern void Task_SetPhase(AssetSequence *, int);

void Equip_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        D_08B64F88.data = 0;
        D_08B64F88.size = 0;
        if (!LayoutRes_Load(D_089B5048, 0x413, 1)) {
            Task_SetState(&menu->sequence, &D_089B4F40, 0);
        }
        if (!ResTable_Add(D_089B506C, 0x413)) {
            Task_SetState(&menu->sequence, &D_089B4F40, 0);
        }
        if (!TexBank_Load(D_089B5088, 0x132, 0)) {
            Task_SetState(&menu->sequence, &D_089B4F40, 0);
        }
        if (!FileRef_Load(D_089B50A8, &D_08B64F88.data, &D_08B64F88.size)) {
            Task_SetState(&menu->sequence, &D_089B4F40, 0);
        }
        Task_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        FileRef_Set(&menu->buffer, D_08B64F88.data, D_08B64F88.size);
        Task_SetState(&menu->sequence, &D_089B4F30, 0);
        break;
    }
    }
}
