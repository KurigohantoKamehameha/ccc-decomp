#include "game/named_id.h"
#include "game/bg_field.h"
#include "game/effect_system_funcs.h"
#include "game/field_file.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
extern "C" {
struct FieldPackInit : FieldPack {
    FieldPackInit()
    {
        id = -1;
        pack = 0;
    }
};

struct ResidentSoundBank {
    int id;

    ResidentSoundBank() : id(-1) {}

    void Load(int);
};

extern FieldFileList *g_ResidentFile;
extern FieldPackList g_ResidentEffects;

extern struct {
    int count;
    ResidentSoundBank **data;
} g_ResidentSoundBanks;
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

inline void *operator new[](unsigned int size)
{
    return Mem_NewArray(size);
}

inline void ResidentSoundBank::Load(int bankId)
{
    Sound_LoadBank((Sound *)g_Sound, bankId);
    id = bankId;
}

inline int FindBank(const char *name)
{
    NamedId table[2];
    table[0].name = "sound/se/zako";
    table[0].id = 0x3E;
    table[1].name = "sound/se/es_school";
    table[1].id = 5;
    int id = -1;
    for (unsigned int i = 0; i < 2; i++) {
        if (!strcmp(table[i].name, name)) {
            id = table[i].id;
            break;
        }
    }
    return id;
}

void Field_LoadResident(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return;
    char path[0x100];
    int kind = bgField->residentKind;
    memset(path, 0, 0xFF);
    if (kind == 1) {
        sprintf(path, "field_new/cmn/dungeon_resident.bin");
    } else {
        sprintf(path, "field_new/cmn/school_resident.bin");
    }
    g_ResidentFile = (FieldFileList *)File_Load(path, 0, 0, -1, 0, 0);
    if (!g_ResidentFile)
        return;
    FieldFileEntry *entries = g_ResidentFile->entries;
    FieldFileEntry *entry = entries;
    for (int i = 0; i < g_ResidentFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2:
            g_ResidentSoundBanks.count++;
            break;
        case 0:
            g_ResidentEffects.count++;
            break;
        }
    }
    entry = entries;
    if (g_ResidentSoundBanks.count > 0) {
        g_ResidentSoundBanks.data = new ResidentSoundBank *[g_ResidentSoundBanks.count];
        memset(g_ResidentSoundBanks.data, 0, g_ResidentSoundBanks.count * 4);
    }
    if (g_ResidentEffects.count > 0) {
        g_ResidentEffects.data = new FieldPack *[g_ResidentEffects.count];
        memset(g_ResidentEffects.data, 0, g_ResidentEffects.count * 4);
    }
    int effectIndex = 0, soundIndex = 0;
    for (int i = 0; i < g_ResidentFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2: {
            ResidentSoundBank *sound = new ResidentSoundBank;
            if (sound) {
                sound->Load(FindBank(entry->name));
                g_ResidentSoundBanks.data[soundIndex] = sound;
                soundIndex++;
            }
            break;
        }
        case 0:
            g_ResidentEffects.data[effectIndex] = new FieldPackInit;
            g_ResidentEffects.data[effectIndex]->pack = File_Load(entry->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack((int)g_ResidentEffects.data[effectIndex]->pack, 1, 0);
            effectIndex++;
            break;
        }
    }
}
