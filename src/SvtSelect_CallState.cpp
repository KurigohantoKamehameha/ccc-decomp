#include "game/svt_select_funcs.h"

struct O;
typedef void (O::*Fn)();

void SvtSelect_CallState(const SvtSelect *svtSelect, SvtSelect *svtSelect2)
{
    if (*((const Fn *)svtSelect))
        (((O *)svtSelect2)->**((const Fn *)svtSelect))();
}
