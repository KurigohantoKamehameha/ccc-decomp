#include "game/funcs.h"
#include "game/protos.h"
struct EventModel;

extern "C" {
unsigned int *memset(unsigned int *param_1, unsigned char param_2, unsigned int param_3);

void EventModel_RequestPak(EventModel *eventModel)
{
    int param_1 = (int)eventModel;
    unsigned char auStack_110[256];

    memset((unsigned int *)auStack_110, 0, 0xff);
    Path_StripExt((void *)(param_1 + 0x6c), auStack_110);
    Pak_Request((char *)auStack_110, 0, 0xffffffff, 0, 0);
    return;
}
}
