#include "game/uv_anim_pak.h"
#include "game/uv_anim_pak_funcs.h"
#include "game/mem_funcs.h"
#include "game/file_funcs.h"

extern "C" {
struct El {
    char p[0x1C];
    int data;
    char q[4];
};

extern char UvAnimData_Dtor[], CharaModelPak_ArrayDelete[];
void func_08988788(void *, int, int, void *, void *, int);

void UvAnimPak_Release(UvAnimPak *uvAnimPak)
{
    if (!uvAnimPak)
        return;
    if (uvAnimPak->refCount == 1) {
        if (uvAnimPak->anims) {
            int i;
            for (i = 0; i < uvAnimPak->count; i++)
                ((struct El *)uvAnimPak->anims)[i].data = 0;
            func_08988788(uvAnimPak->anims, -1, 0x24, UvAnimData_Dtor, CharaModelPak_ArrayDelete, 0);
        }
        if (uvAnimPak->file) {
            File_Free(*(void **)uvAnimPak->file);
            Mem_Free(uvAnimPak->file);
        }
        Mem_Free(uvAnimPak);
    } else if (uvAnimPak->refCount > 1)
        uvAnimPak->refCount--;
}
}
