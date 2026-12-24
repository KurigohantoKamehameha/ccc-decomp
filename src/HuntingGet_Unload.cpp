#include "game/funcs.h"
struct HuntingGet;

#ifdef __cplusplus
extern "C" {
#endif
int ResTable_Remove(int);
int Mob_Delete(int);
extern int D_089BC058;
extern int D_089BC070;

void HuntingGet_Unload(HuntingGet *huntingGet)
{
    int temp_a0;
    int temp_s0;

    LayoutRes_Unload(0x4C);
    TexBank_Free(0x101);
    ResTable_Remove(0x23);
    temp_a0 = (*(int *)((char *)huntingGet + 0x48));
    if (temp_a0 != 0) {
        Mob_Delete(temp_a0);
    }
    temp_s0 = (*(int *)((char *)huntingGet + 0x50));
    if (temp_s0 < 2) {
        if (temp_s0 >= 0) {
            Pak_Release((int)(&D_089BC058));
        }
    } else if (temp_s0 < 4) {
        Pak_Release((int)(&D_089BC070));
    }
}

#ifdef __cplusplus
}
#endif
