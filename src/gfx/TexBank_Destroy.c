#include "game/tex_bank.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/tex_bank_funcs.h"
int __vec_delete();

void TexBank_Destroy(struct TexBankEntry *entry)
{
    int *file;
    int id;

    TexBank_DestroyStub();
    __vec_delete(entry->textures, -1, 0x18, 0, 0x1, 0);
    file = entry->file;
    if (file != 0) {
        File_Free(*file);
        Mem_Free(entry->file);
        entry->file = 0;
    }
    id = entry->id;
    if (id != -1) {
        TexBank_SetSlot(id, -1);
    }
    entry->textures = 0;
    entry->id = -1;
}
