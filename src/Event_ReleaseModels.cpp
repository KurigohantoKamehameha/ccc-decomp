#include "game/event_model_funcs.h"
#include "game/event_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int *EventRes_GetModel(int, int);

void Event_ReleaseModels(int *arg0)
{
    int var_s1;

    var_s1 = 0;
    do {
        if (((*(int *)((char *)(EventRes_GetModel((*(int *)((char *)arg0 + 0x1C0)), var_s1)) + 4)) != 0) &&
            (*EventRes_GetModel((*(int *)((char *)arg0 + 0x1C0)), var_s1) >= 0)) {
            EventModel_Release((EventModel *)(*(int *)((char *)(EventRes_GetModel((*(int *)((char *)arg0 + 0x1C0)), var_s1)) + 4)));
        }
        var_s1 += 1;
    } while (var_s1 < 0xA);
}

#ifdef __cplusplus
}
#endif
