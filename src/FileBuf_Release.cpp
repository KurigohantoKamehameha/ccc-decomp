#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
void FileBuf_Release(void *buf)
{
    int temp_a1;

    if ((*(int *)((char *)buf + 0)) != 0) {
        temp_a1 = (*(int *)((char *)buf + 8));
        if (temp_a1 & 1) {
            (*(int *)((char *)buf + 8)) = (int) (temp_a1 & ~1);
            FileRef_Free(buf);
        }
    }
}

#ifdef __cplusplus
}
#endif
