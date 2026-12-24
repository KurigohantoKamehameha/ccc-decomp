#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldScene_HasNoFade(int);

int Field_HasNoFade(void)
{
    int temp_v0;

    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        return FieldScene_HasNoFade(temp_v0);
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
