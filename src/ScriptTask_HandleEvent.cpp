#include "game/script_task_funcs.h"

struct S1;

struct S1 {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x1B];
    int scriptFlags;
};

int ScriptTask_HandleEvent(void *p0Arg, int p1)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p1 != 0) {
        return 0;
    }
    if ((p0->scriptFlags & 0x80) == 0) {
        return 0;
    }
    p0->done = 0x1;
    return 0;
}
