#include "game/funcs.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK ObjFile_FreeBuffers(void *);
M2C_UNK ListLink_Dtor(void *, M2C_UNK);
M2C_UNK ListLink_Remove(void *);
s32 strcmp(void *, s32);
extern M2C_UNK g_ObjFileList;

void Pak_Release(s32 arg0)
{
    void *var_a0;
    void *var_s1;
    var_s1 = *((void **)(((s8 *)(&g_ObjFileList)) + 4));
    if (var_s1 != 0) {
        var_a0 = (void *)(((s8 *)var_s1) + 0x18);
    loop_2:
        if (!(strcmp(var_a0, arg0) != 0)) {
            ObjFile_FreeBuffers(var_s1);
            ListLink_Remove(var_s1);
            ListLink_Dtor(var_s1, 0);
            Heap_FreeOrFail(Heap_Get(3), var_s1);
        } else {
            var_s1 = *((void **)(((s8 *)var_s1) + 4));
            var_a0 = (void *)(((s8 *)var_s1) + 0x18);
            if (var_s1 == 0) {
            } else {
                goto loop_2;
            }
        }
    }
}
}
