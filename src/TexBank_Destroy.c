#include "game/tex_bank.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/tex_bank_funcs.h"
int __vec_delete();

void TexBank_Destroy(struct TexBankEntry *arg0)
{
    int *temp_a0;
    int temp_a0_2;

    TexBank_DestroyStub();
    __vec_delete(arg0->textures, -1, 0x18, 0, 0x1, 0);
    temp_a0 = arg0->file;
    if (temp_a0 != 0) {
        File_Free(*temp_a0);
        Mem_Free(arg0->file);
        arg0->file = 0;
    }
    temp_a0_2 = arg0->id;
    if (temp_a0_2 != -1) {
        TexBank_SetSlot(temp_a0_2, -1);
    }
    arg0->textures = 0;
    arg0->id = -1;
}
