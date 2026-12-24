extern "C" {
void Pak_Release(int);
}
#include "game/info_matrix.h"
extern "C" char s_pack_infomatrixex_pak[];
extern "C" char InfoMatrix_Finish_method[];
extern "C" int InfoMatrix_SetState(void *, void *, int);

extern "C" int InfoMatrix_ReleasePack(InfoMatrix *matrix)
{
    Pak_Release((int)((&s_pack_infomatrixex_pak)));
    int result = InfoMatrix_SetState(((char *)&matrix->state), (&InfoMatrix_Finish_method), 0);
    return result;
}
