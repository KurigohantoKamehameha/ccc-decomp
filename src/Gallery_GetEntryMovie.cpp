#include "game/gallery_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Gallery_GetEntryMovie(int arg0, int arg1, int arg2)
{
    void *temp_v0;

    temp_v0 = (void *)Gallery_GetEntry(arg0, arg1, arg2);
    if (Gallery_CheckEntryFlags(arg0, (int)temp_v0) == 0) {
        return -1;
    }
    return (*(int *)((char *)temp_v0 + 0x10));
}

#ifdef __cplusplus
}
#endif
