#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int InfoMatrix_GetEntryState(signed char *matrix, int sub)
{
    if ((sub < 0) || (sub >= 3)) {
        return 0x30;
    }
    return InfoMatrix_GetIdEntryState((InfoMatrix *)matrix, InfoMatPop_IndexToId((*(int *)((char *)matrix + 0x1224))), sub);
}

#ifdef __cplusplus
}
#endif
