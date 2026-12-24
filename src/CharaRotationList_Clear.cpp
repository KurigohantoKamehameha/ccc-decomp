#include "game/chara_rotation_list_funcs.h"
#include "game/mem_funcs.h"

struct S1 {
    char pad0[0x4];
    int entries;
    int count;
};

void CharaRotationList_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (!(p0->entries == 0)) {
        Mem_FreeHeap3((void *)p0->entries);
        p0->entries = 0;
    }
    p0->count = 0;
}
