#include "game/bg_field.h"
#include "game/field_scene.h"
#include "game/field_file.h"
extern "C" {

struct LevelFile {
    int count;
    char pad04[0xC];
    FieldFileEntry entries[1];
};

struct Item8 {
    int id;
    void *pack;

    Item8() : id(-1), pack(0) {}
};

struct List8 {
    int count;
    Item8 **arr;
};

BgField *BgField_Get(void);
FieldScene *Field_Get(void);
int Area_IsDungeon(int);
int Area_UsesDungeonPaks(int);
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void *File_Load(const char *, int, int, int, int, int);
void *Mem_NewArray(unsigned int);
void *Mem_New(unsigned int);
void EffectSystem_AddPack(void *, int, int);

extern char D_08A1FBF8[];
extern char D_08A1FC20[];
extern LevelFile *g_LevelFile;
extern List8 g_LevelSoundBanks;
extern List8 g_LevelEffects;
}

inline void *operator new(unsigned int n)
{
    return Mem_New(n);
}

inline void *operator new[](unsigned int n)
{
    return Mem_NewArray(n);
}

extern "C" void Field_LoadLevelData(void)
{
    char buf[0x100];
    BgField *bg = BgField_Get();
    if (!bg)
        return;
    int lvl = Field_Get()->areaId;
    int isSub = 0;
    int id;
    if (Area_IsDungeon(lvl) || Area_UsesDungeonPaks(lvl)) {
        id = bg->dungeonLevel;
        isSub = 1;
    } else {
        id = bg->fieldLevel;
    }
    if (id == -1)
        return;
    memset(buf, 0, 0xFF);
    if (isSub) {
        sprintf(buf, D_08A1FBF8, id);
    } else {
        sprintf(buf, D_08A1FC20, id);
    }
    g_LevelFile = (LevelFile *)File_Load(buf, 0, 0, -1, 0, 0);
    if (!g_LevelFile)
        return;
    FieldFileEntry *entries = g_LevelFile->entries;
    FieldFileEntry *e = entries;
    for (int i = 0; i < g_LevelFile->count; i++, e++) {
        if (!e)
            continue;
        switch (e->type) {
        case 2:
            g_LevelSoundBanks.count++;
            break;
        case 0:
            g_LevelEffects.count++;
            break;
        }
    }
    e = entries;
    if (g_LevelSoundBanks.count > 0) {
        g_LevelSoundBanks.arr = new Item8 *[g_LevelSoundBanks.count];
        memset(g_LevelSoundBanks.arr, 0, g_LevelSoundBanks.count * 4);
    }
    if (g_LevelEffects.count > 0) {
        g_LevelEffects.arr = new Item8 *[g_LevelEffects.count];
        memset(g_LevelEffects.arr, 0, g_LevelEffects.count * 4);
    }
    int idx = 0;
    for (int i = 0; i < g_LevelFile->count; i++, e++) {
        if (!e)
            continue;
        switch (e->type) {
        case 0:
            g_LevelEffects.arr[idx] = new Item8;
            g_LevelEffects.arr[idx]->pack = File_Load(e->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack(g_LevelEffects.arr[idx]->pack, 1, 0);
            idx++;
            break;
        case 1:
            break;
        }
    }
}
