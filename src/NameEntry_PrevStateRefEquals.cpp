#include "game/name_entry_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int NameEntry_PrevStateRefEquals(void *arg0, const MethodPtr *methodPtr)
{
    int var_a2;

    var_a2 = 0;
    if (((*(short *)((char *)arg0 + 0xA)) == (*(short *)((char *)methodPtr + 2))) &&
        ((*(short *)((char *)arg0 + 8)) == (*(short *)((char *)methodPtr + 0))) &&
        ((*(int *)((char *)arg0 + 0xC)) == (*(int *)((char *)methodPtr + 4)))) {
        var_a2 = 1;
    }
    return var_a2 & 0xFF;
}

#ifdef __cplusplus
}
#endif
