#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
void ActorMgr_Unlink(void *arg0)
{
    if (!((*(int *)((char *)arg0 + 0x1C)) & 0x20)) {
        DList_Remove(((void *)((signed char *)arg0 + 0x910)));
        (*(int *)((char *)arg0 + 0x1C)) = (int) ((*(int *)((char *)arg0 + 0x1C)) | 0x20);
    }
}

#ifdef __cplusplus
}
#endif
