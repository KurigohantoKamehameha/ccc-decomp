#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pak_funcs.h"
#include "game/obj_file_globals.h"

extern "C" {

void Pak_Release(int arg0)
{
    void *var_a0;
    void *var_s1;
    var_s1 = *((void **)(((signed char *)(&g_ObjFileList)) + 4));
    if (var_s1 != 0) {
        var_a0 = (void *)(((signed char *)var_s1) + 0x18);
    loop_2:
        if (!(strcmp((const char *)var_a0, (const char *)arg0) != 0)) {
            ObjFile_FreeBuffers((ObjFileEntry *)var_s1);
            ListLink_Remove((ListLink *)var_s1);
            ListLink_Dtor((ObjFileEntry *)var_s1, 0);
            Heap_FreeOrFail(Heap_Get(3), var_s1);
        } else {
            var_s1 = *((void **)(((signed char *)var_s1) + 4));
            var_a0 = (void *)(((signed char *)var_s1) + 0x18);
            if (var_s1 == 0) {
            } else {
                goto loop_2;
            }
        }
    }
}
}
