#include "game/character_data.h"
extern "C" {
#include "game/funcs.h"
extern void *Heap3_NewTagged(unsigned, int);
extern void DList_Init(void *);
extern void DList_InsertBefore(void *, void *);
extern char g_CharaDataList[1], s_chr_s_0000_ex_dat_2[1], s_chr_s_0000_dat_2[1];
extern int sprintf(char *, const char *, ...);
}

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

inline void *operator new(unsigned, void *p)
{
    return p;
}

extern "C" CharacterData *Chara_LoadData(int id, unsigned int flags, int arg10, int arg0C, unsigned char mode)
{
    char path[64];
    if (id == -1)
        return 0;
    CharacterData *entry = CharaData_Find(id);
    if (entry)
        return entry;
    if (mode)
        entry = new (Heap3_NewTagged(sizeof(CharacterData), 1)) CharacterData;
    else
        entry = new CharacterData;

    DList_Init(&entry->owner);
    entry->owner = entry;
    entry->id = id;
    entry->flags = flags;
    entry->costume = arg10;
    entry->variant = arg0C;
    entry->group = -1;
    for (int i = 0; i < 8; ++i)
        entry->motionPaks[i] = 0;
    entry->uvAnimPak = 0;
    entry->texBank = 0;
    entry->f18 = 0;
    entry->effectPack = 0;
    entry->group = CharaId_GetBase(id);
    DList_InsertBefore(g_CharaDataList, &entry->owner);
    if (entry->flags & 0x1000)
        sprintf(path, s_chr_s_0000_ex_dat_2, g_CharaNames[CharaId_GetBase(id)]);
    else
        sprintf(path, s_chr_s_0000_dat_2, g_CharaNames[CharaId_GetBase(id)]);
    entry->file = File_Load(path, 0, 0, -1, 0, 0);
    return entry;
}
