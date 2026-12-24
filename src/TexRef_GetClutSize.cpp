#include "game/tex_ref_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int TexRef_GetClutSize(TexRef *texRef)
{
    unsigned short temp_a0;
    unsigned short temp_a1;
    void *temp_a0_2;

    if ((*(int *)((char *)texRef + 0)) & 4) {
        temp_a0_2 = (*(void **)((char *)((*(void **)((char *)texRef + 0x14))) + 0xC));
        temp_a1 = (*(unsigned short *)((char *)temp_a0_2 + 0));
        temp_a0 = (*(unsigned short *)((char *)temp_a0_2 + 2));
        if ((int)temp_a1 < 2) {
            if ((int)temp_a1 >= 0) {
                return temp_a0 * 2;
            }

            return 0;
        }
        if ((int)temp_a1 >= 3) {
            if ((int)temp_a1 < 4) {
                return temp_a0 * 4;
            }

            return 0;
        }
        return temp_a0 * 2;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
