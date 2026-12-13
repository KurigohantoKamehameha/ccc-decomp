extern "C" {

typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad00[0x10];
    int step;
} AssetSequence;
typedef struct StateHandler StateHandler;

extern void *LayoutRes_Load(const char *, int, int);
extern int func_088E5674(const char *, int);
extern int TexBank_Load(const char *, int, int);
extern int func_088B988C(int);
extern void *File_Load(const char *, int, unsigned int *, int, int, int);

typedef struct {
    AssetBuffer general;
    AssetBuffer records;
    AssetBuffer extra;
    void *models[5];
    void *images[5];
} CachedAssets;
typedef struct {
    char contents[0x60];
} Record;

typedef struct {
    char pad00[0x230];
    AssetSequence sequence;
    char pad244[0x15C];
    Record entries[12];
} Menu;

extern void *memcpy(void *, const void *, unsigned int);
extern CachedAssets D_08B65540;
extern const StateHandler D_089B9218;
extern const StateHandler D_089B91F8;
extern void func_089A3080(AssetSequence *, const StateHandler *, unsigned char);
extern void func_089A30C0(AssetSequence *, int);
extern const char D_089B9C04[1];
extern const char D_089B9C20[1];
extern const char D_089B9C3C[1];
extern const char D_089B9C58[1];
extern const char D_089B9C74[1];
extern const char D_089B9C90[1];
extern const char D_089B9CAC[1];
extern const char D_089B9CC8[1];
extern const char D_089B9CE0[1];
extern const char D_089B9D00[1];

void Sg_LoadAssets(Menu *menu)
{
    int step = menu->sequence.step;
    switch (step) {
    case 0: {
        D_08B65540.general.data = 0;
        D_08B65540.general.size = 0;
        D_08B65540.records.data = 0;
        D_08B65540.records.size = 0;
        D_08B65540.extra.data = 0;
        D_08B65540.extra.size = 0;
        for (unsigned int index = 0; index < 5; ++index) {
            D_08B65540.models[index] = 0;
        }
        for (unsigned int index = 0; index < 5; ++index) {
            D_08B65540.images[index] = 0;
        }
        if (!LayoutRes_Load(D_089B9C04, 0x429, 1) ||
            !LayoutRes_Load(D_089B9C20, 0x42A, 1) ||
            !LayoutRes_Load(D_089B9C3C, 0x42B, 1) ||
            !LayoutRes_Load(D_089B9C58, 0x42D, 1) ||
            !func_088E5674(D_089B9C74, 0x429) ||
            !func_088E5674(D_089B9C90, 0x42A) ||
            !func_088E5674(D_089B9CAC, 0x42B) ||
            !func_088E5674(D_089B9CC8, 0x42D) ||
            !TexBank_Load(D_089B9CE0, 0x258, 0)) {
            func_089A3080(&menu->sequence, &D_089B9218, 0);
            break;
        }
        if (!func_088B988C(0x429) ||
            !func_088B988C(0x42A) ||
            !func_088B988C(0x42B)) {
            func_089A3080(&menu->sequence, &D_089B9218, 0);
            return;
        }
        func_089A30C0(&menu->sequence, 1);
        break;
    }
    case 1: {
        D_08B65540.records.size = 0;
        D_08B65540.records.data = File_Load(D_089B9D00, 0, &D_08B65540.records.size, -1, 0, 0);
        AssetSequence *sequence = &menu->sequence;
        const unsigned char *file = static_cast<const unsigned char *>(D_08B65540.records.data);
        if (!file || !D_08B65540.records.size) {
            func_089A3080(sequence, &D_089B9218, 0);
            break;
        }
        if (D_08B65540.records.size / sizeof(Record) != 12) {
            func_089A3080(sequence, &D_089B9218, 0);
            break;
        }
        const unsigned char *source = file;
        int index = 0;
        Record *destination = menu->entries;
        do {
            memcpy(destination, source, sizeof(Record));
            ++index;
            source += sizeof(Record);
            ++destination;
        } while (index < 12);
        func_089A3080(sequence, &D_089B91F8, 0);
        break;
    }
    }
}

}
