#include "game/svt_select.h"
#include "game/state_of.h"

extern "C" void SvtSelect_SetParam(void *state, const SvtSelectParams *svtSelectParams)
{
    if (*svtSelectParams != ((StateOf<SvtSelectParams> *)state)->params) {
        SvtSelectParams *params = &((StateOf<SvtSelectParams> *)state)->params;
        *params = *svtSelectParams;
    }
}
