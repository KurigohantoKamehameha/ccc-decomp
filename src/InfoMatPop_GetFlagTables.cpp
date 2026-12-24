#include "game/info_mat_pop_funcs.h"

extern "C" {
unsigned int InfoMatPop_GetFlagTables(unsigned int param_1, unsigned int *param_2, unsigned int *param_3)
{
    unsigned int uVar1;
    if ((param_2 != (unsigned int *)0x0) && (param_3 != (unsigned int *)0x0)) {
        *param_2 = 0xffffffff;
        param_2[1] = 0xffffffff;
        param_2[2] = 0xffffffff;
        param_2[3] = 0xffffffff;
        param_2[4] = 0xffffffff;
        param_2[5] = 0xffffffff;
        *param_3 = 0xffffffff;
        param_3[1] = 0xffffffff;
        param_3[2] = 0xffffffff;
        param_3[3] = 0xffffffff;
        param_3[4] = 0xffffffff;
        param_3[5] = 0xffffffff;
        ;
        switch (param_1) {
        case 0:
            *param_2 = 0x84e;
            param_2[1] = 0x861;
            param_2[2] = 0x862;
            param_2[3] = 0x863;
            param_2[4] = 0x894;
            param_2[5] = 0x8dc;
            *param_3 = 0x88c;
            param_3[1] = 0x864;
            param_3[2] = 0x865;
            param_3[3] = 0x866;
            param_3[4] = 0x89c;
            param_3[5] = 0x8cc;
            return 1;

        case 1:
            *param_2 = 0x852;
            param_2[1] = 0x86d;
            param_2[2] = 0x86e;
            param_2[3] = 0x86f;
            param_2[4] = 0x896;
            param_2[5] = 0x8de;
            *param_3 = 0x88e;
            param_3[1] = 0x870;
            param_3[2] = 0x871;
            param_3[3] = 0x872;
            param_3[4] = 0x89e;
            param_3[5] = 0x8ce;
            return 1;

        case 2:
            *param_2 = 0x858;
            param_2[1] = 0x87f;
            param_2[2] = 0x880;
            param_2[3] = 0x881;
            param_2[4] = 0x899;
            param_2[5] = 0x8e1;
            *param_3 = 0x891;
            param_3[1] = 0x882;
            param_3[2] = 0x883;
            param_3[3] = 0x884;
            param_3[4] = 0x8a1;
            param_3[5] = 0x8d1;
            return 1;

        case 3:
            *param_2 = 0x856;
            param_2[1] = 0x879;
            param_2[2] = 0x87a;
            param_2[3] = 0x87b;
            param_2[4] = 0x898;
            param_2[5] = 0x8e0;
            *param_3 = 0x890;
            param_3[1] = 0x87c;
            param_3[2] = 0x87d;
            param_3[3] = 0x87e;
            param_3[4] = 0x8a0;
            param_3[5] = 0x8d0;
            return 1;

        case 4:
            *param_2 = 0x854;
            param_2[1] = 0x873;
            param_2[2] = 0x874;
            param_2[3] = 0x875;
            param_2[4] = 0x897;
            param_2[5] = 0x8df;
            *param_3 = 0x88f;
            param_3[1] = 0x876;
            param_3[2] = 0x877;
            param_3[3] = 0x878;
            param_3[4] = 0x89f;
            param_3[5] = 0x8cf;
            return 1;

        case 5:
            *param_2 = 0x84c;
            param_2[1] = 0x85b;
            param_2[2] = 0x85c;
            param_2[3] = 0x85d;
            param_2[4] = 0x893;
            param_2[5] = 0x8db;
            *param_3 = 0x88b;
            param_3[1] = 0x85e;
            param_3[2] = 0x85f;
            param_3[3] = 0x860;
            param_3[4] = 0x89b;
            param_3[5] = 0x8cb;
            return 1;

        case 6:
            *param_2 = 0x850;
            param_2[1] = 0x867;
            param_2[2] = 0x868;
            param_2[3] = 0x869;
            param_2[4] = 0x895;
            param_2[5] = 0x8dd;
            *param_3 = 0x88d;
            param_3[1] = 0x86a;
            param_3[2] = 0x86b;
            param_3[3] = 0x86c;
            param_3[4] = 0x89d;
            param_3[5] = 0x8cd;
            return 1;

        case 7:
            *param_2 = 0x85a;
            param_2[1] = 0x885;
            param_2[2] = 0x886;
            param_2[3] = 0x887;
            param_2[4] = 0x89a;
            param_2[5] = 0x8e2;
            *param_3 = 0x892;
            param_3[1] = 0x888;
            param_3[2] = 0x889;
            param_3[3] = 0x88a;
            param_3[4] = 0x8a2;
            param_3[5] = 0x8d2;
            return 1;
        }
    }
    return 4 * 0;
}
}
