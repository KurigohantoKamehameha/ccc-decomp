extern "C" {
struct BgField {
    char pad00[0x1A4];
    int f1A4;
    int f1A8;
};

struct Field {
    char pad00[0x50];
    int f50;
};

struct Entry {
    int type;
    char name[0x3C];
};

struct LevelFile {
    int count;
    char pad04[0xC];
    Entry entries[1];
};

struct Item8 {
    int f00;
    void *f04;
    Item8() : f00(-1), f04(0) {}
};

struct List8 {
    int count;
    Item8 **arr;
};

BgField *BgField_Get(void);
Field *Field_Get(void);
int Area_IsDungeon(int);
int func_0896B24C(int);
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void *File_Load(const char *, int, int, int, int, int);
void *Mem_NewArray(unsigned int);
void *Mem_New(unsigned int);
void EffectSystem_AddPack(void *, int, int);

extern char D_08A1FBF8[];
extern char D_08A1FC20[];
extern LevelFile *D_08A2B540;
extern List8 D_08B6CA20;
extern List8 D_08B6CA28;
}

inline void *operator new(unsigned int n) {
    return Mem_New(n);
}

inline void *operator new[](unsigned int n) {
    return Mem_NewArray(n);
}

extern "C" void Field_LoadLevelData(void) {
    char buf[0x100];
    BgField *bg = BgField_Get();
    if (!bg) return;
    int lvl = Field_Get()->f50;
    int isSub = 0;
    int id;
    if (Area_IsDungeon(lvl) || func_0896B24C(lvl)) {
        id = bg->f1A4;
        isSub = 1;
    } else {
        id = bg->f1A8;
    }
    if (id == -1) return;
    memset(buf, 0, 0xFF);
    if (isSub) {
        sprintf(buf, D_08A1FBF8, id);
    } else {
        sprintf(buf, D_08A1FC20, id);
    }
    D_08A2B540 = (LevelFile *)File_Load(buf, 0, 0, -1, 0, 0);
    if (!D_08A2B540) return;
    Entry *entries = D_08A2B540->entries;
    Entry *e = entries;
    for (int i = 0; i < D_08A2B540->count; i++, e++) {
        if (!e) continue;
        switch (e->type) {
        case 2:
            D_08B6CA20.count++;
            break;
        case 0:
            D_08B6CA28.count++;
            break;
        }
    }
    e = entries;
    if (D_08B6CA20.count > 0) {
        D_08B6CA20.arr = new Item8 *[D_08B6CA20.count];
        memset(D_08B6CA20.arr, 0, D_08B6CA20.count * 4);
    }
    if (D_08B6CA28.count > 0) {
        D_08B6CA28.arr = new Item8 *[D_08B6CA28.count];
        memset(D_08B6CA28.arr, 0, D_08B6CA28.count * 4);
    }
    int idx = 0;
    for (int i = 0; i < D_08A2B540->count; i++, e++) {
        if (!e) continue;
        switch (e->type) {
        case 0:
            D_08B6CA28.arr[idx] = new Item8;
            D_08B6CA28.arr[idx]->f04 = File_Load(e->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack(D_08B6CA28.arr[idx]->f04, 1, 0);
            idx++;
            break;
        case 1:
            break;
        }
    }
}
