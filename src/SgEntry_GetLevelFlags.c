#include "game/save.h"
extern const int D_089BA000[3], D_089BA00C[3], D_089BA018[3], D_089BA024[3], D_089BA030[3], D_089BA03C[3], D_089BA048[3], D_089BA054[3], D_089BA060[3], D_089BA06C[3], D_089BA078[3], D_089BA084[3];
const int * SgEntry_GetLevelFlags(int id)
{
    const int *none = 0;
    switch (id) {
    case 0: return D_089BA000;
    case 1: return D_089BA00C;
    case 2: return D_089BA018;
    case 3: return D_089BA024;
    case 4: return D_089BA030;
    case 5: return D_089BA03C;
    case 6:
        switch (g_Save.f38) {
        case 17: return D_089BA060;
        case 18: return D_089BA06C;
        case 19: return D_089BA078;
        case 20: return D_089BA084;
        }
        break;
    case 7: return D_089BA048;
    case 8: none = D_089BA054; break;
    }
    return none;
}
