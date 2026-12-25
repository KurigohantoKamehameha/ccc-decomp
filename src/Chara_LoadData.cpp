#include "game/character_data.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/d_list_funcs.h"
#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/chara_data_globals.h"
extern "C" {
extern char s_chr_s_0000_ex_dat_2[1], s_chr_s_0000_dat_2[1];
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

CharacterData *Chara_LoadData(int id, unsigned int flags, int arg10, int arg0C, unsigned char mode)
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

    DList_Init((DListNode *)&entry->owner);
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
    DList_InsertBefore((DListNode *)((char *)&g_CharaDataList), (DListNode *)&entry->owner);
    if (entry->flags & 0x1000)
        sprintf(path, s_chr_s_0000_ex_dat_2, g_CharaNames[CharaId_GetBase(id)]);
    else
        sprintf(path, s_chr_s_0000_dat_2, g_CharaNames[CharaId_GetBase(id)]);
    entry->file = File_Load(path, 0, 0, -1, 0, 0);
    return entry;
}
