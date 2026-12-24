#include "game/event_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"

extern "C" {
void EventModel_RequestPak(EventModel *eventModel)
{
    int param_1 = (int)eventModel;
    unsigned char auStack_110[256];

    memset((unsigned int *)auStack_110, 0, 0xff);
    Path_StripExt((const char *)(void *)(param_1 + 0x6c), (char *)auStack_110);
    Pak_Request((char *)auStack_110, 0, 0xffffffff, 0, 0);
    return;
}
}
