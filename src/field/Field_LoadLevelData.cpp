#include "game/bg_field.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/field_scene.h"
#include "game/field_file.h"
#include "game/mem_funcs.h"
#include "game/area_funcs.h"
#include "game/file_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/libc_funcs.h"
extern "C" {
struct FieldPackInit : FieldPack {
    FieldPackInit()
    {
        id = -1;
        pack = 0;
    }
};

extern FieldFileList *g_LevelFile;
extern FieldPackList g_LevelSoundBanks;
extern FieldPackList g_LevelEffects;
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

inline void *operator new[](unsigned int size)
{
    return Mem_NewArray(size);
}

extern "C" void Field_LoadLevelData(void)
{
    char buf[0x100];
    BgField *bg = (BgField *)BgField_Get();
    if (!bg)
        return;
    int lvl = ((FieldScene *)Field_Get())->areaId;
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
        sprintf(buf, "field_new/cmn/dungeon_level_%02d.bin", id);
    } else {
        sprintf(buf, "field_new/cmn/school_area_%02d.bin", id);
    }
    g_LevelFile = (FieldFileList *)File_Load(buf, 0, 0, -1, 0, 0);
    if (!g_LevelFile)
        return;
    FieldFileEntry *entries = g_LevelFile->entries;
    FieldFileEntry *entry = entries;
    for (int i = 0; i < g_LevelFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2:
            g_LevelSoundBanks.count++;
            break;
        case 0:
            g_LevelEffects.count++;
            break;
        }
    }
    entry = entries;
    if (g_LevelSoundBanks.count > 0) {
        g_LevelSoundBanks.data = new FieldPack *[g_LevelSoundBanks.count];
        memset(g_LevelSoundBanks.data, 0, g_LevelSoundBanks.count * 4);
    }
    if (g_LevelEffects.count > 0) {
        g_LevelEffects.data = new FieldPack *[g_LevelEffects.count];
        memset(g_LevelEffects.data, 0, g_LevelEffects.count * 4);
    }
    int idx = 0;
    for (int i = 0; i < g_LevelFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 0:
            g_LevelEffects.data[idx] = new FieldPackInit;
            g_LevelEffects.data[idx]->pack = File_Load(entry->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack((int)g_LevelEffects.data[idx]->pack, 1, 0);
            idx++;
            break;
        case 1:
            break;
        }
    }
}
