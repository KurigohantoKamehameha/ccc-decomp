#include "game/dead_end.h"

#ifdef __cplusplus
extern "C" {
#endif
void DeadEnd_UpdateImage(void *);
void DeadEnd_UpdateEventUi(void *);

void DeadEnd_UpdateMain(DeadEnd *end)
{
    if (end->kind == 2) {
        DeadEnd_UpdateEventUi(end);
        return;
    }
    DeadEnd_UpdateImage(end);
}

#ifdef __cplusplus
}
#endif
