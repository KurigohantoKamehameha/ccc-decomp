#include "game/info_matrix.h"
#include "game/state_prop.h"

extern "C" char s_pack_infomatrixex[1];
extern "C" MethodPtr InfoMatrix_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void InfoMatrix_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void InfoMatrix_SetState(void *, const MethodPtr *, bool);

extern "C" void InfoMatrix_LoadPack(struct InfoMatrix *matrix)
{
    switch (matrix->state.phase) {
    case 0:
        Pak_Request(s_pack_infomatrixex, 0, -1, 0, 0);
        InfoMatrix_SetPhase(((char *)&matrix->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            InfoMatrix_SetState(((char *)&matrix->state), &InfoMatrix_LoadAssets_method, false);
        break;
    }
}
