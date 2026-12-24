#include "game/script.h"
#include "game/list_link_funcs.h"
#include "game/script_funcs.h"
#include "game/script_task_funcs.h"
struct S1;

struct S1 {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x1B];
    int scriptFlags;
};

void ScriptTask_Update(void *p0)
{
    if (!((((S1 *)p0)->scriptFlags & 0x8) != 0)) {
        Script_Update((Script *)((int)(((char *)((S1 *)p0) + 80))), 0x1);
        if (!((((S1 *)p0)->scriptFlags & 0x1) == 0)) {
            ListLink_Remove((ListLink *)((char *)((S1 *)p0) + 304));
            ((S1 *)p0)->done = 0x1;
        }
    }
    return;
}
