#include "game/backlog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Backlog_AddLine(void *arg0, int arg1, int arg2, int arg3)
{
    if ((*(int *)((char *)arg0 + 0xEC)) == 0) {
        if (arg3 == 1) {
            Backlog_Push((Backlog *)arg0, 0, 0);
        }
    }
    Backlog_Push((Backlog *)arg0, arg1, arg2);
    (*(int *)((char *)arg0 + 0xEC)) = arg3;
}

#ifdef __cplusplus
}
#endif
