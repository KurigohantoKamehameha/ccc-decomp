#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int memset(signed char *, int, int);

void InfoMatrixGroups_MarkSeen(unsigned char *arg0)
{
    int var_a0;
    int var_s2;
    unsigned char *var_a1;
    unsigned char *var_s1;

    var_s2 = 0;
    var_s1 = arg0;
    do {
        if (Flag_Get((*(int *)((char *)var_s1 + 0))) != 0) {
            Flag_Set((*(int *)((char *)var_s1 + 0x18)), 1);
        }
        var_s2 += 1;
        var_s1 = (unsigned char *)(signed char *)((signed char *)var_s1 + 4);
    } while (var_s2 < 5);
    if ((*(unsigned char *)((char *)arg0 + 0x221)) != 0) {
        Flag_Set((*(int *)((char *)arg0 + 0x48)), 1);
    }
    (*(int *)((char *)arg0 + 0x48)) = -1;
    memset(((signed char *)((signed char *)arg0 + 0x90)), -1, 0x180);
    (*(int *)((char *)arg0 + 0x210)) = 0;
    var_a0 = 0;
    var_a1 = arg0;
    do {
        var_a1 = arg0 + var_a0;
        var_a0 += 1;
        (*(signed char *)((char *)var_a1 + 0x21C)) = 0;
    } while (var_a0 < 6);
}

#ifdef __cplusplus
}
#endif
