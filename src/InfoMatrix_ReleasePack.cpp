#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"
#include "game/pak_funcs.h"
extern "C" char s_pack_infomatrixex_pak[];
extern "C" char InfoMatrix_Finish_method[];
extern "C" int InfoMatrix_SetState(void *, void *, int);

int InfoMatrix_ReleasePack(InfoMatrix *matrix)
{
    Pak_Release((int)((&s_pack_infomatrixex_pak)));
    int result = InfoMatrix_SetState(((char *)&matrix->state), (&InfoMatrix_Finish_method), 0);
    return result;
}
