#include "game/funcs.h"
extern "C" {

int ObjFile_FreeBuffers(void *);
int ListLink_Dtor(void *, int);
int ListLink_Remove(void *);
int strcmp(void *, int);
extern int g_ObjFileList;

void Pak_Release(int arg0)
{
    void *var_a0;
    void *var_s1;
    var_s1 = *((void **)(((signed char *)(&g_ObjFileList)) + 4));
    if (var_s1 != 0) {
        var_a0 = (void *)(((signed char *)var_s1) + 0x18);
    loop_2:
        if (!(strcmp(var_a0, arg0) != 0)) {
            ObjFile_FreeBuffers(var_s1);
            ListLink_Remove(var_s1);
            ListLink_Dtor(var_s1, 0);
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
