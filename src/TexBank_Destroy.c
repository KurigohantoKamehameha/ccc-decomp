#include "game/funcs.h"
struct S0 { int f0; char pad4[0x4]; int f8; void *fC; };
int __vec_delete();
int TexBank_SetSlot(int, int);
int func_088F07F0();

void TexBank_Destroy(struct S0 *arg0) {
    int *temp_a0;
    int temp_a0_2;

    func_088F07F0();
    __vec_delete(arg0->f8, -1, 0x18, 0, 0x1, 0);
    temp_a0 = arg0->fC;
    if (temp_a0 != 0) {
        File_Free(*temp_a0);
        Mem_Free(arg0->fC);
        arg0->fC = 0;
    }
    temp_a0_2 = arg0->f0;
    if (temp_a0_2 != -1) {
        TexBank_SetSlot(temp_a0_2, -1);
    }
    arg0->f8 = 0;
    arg0->f0 = -1;
}
