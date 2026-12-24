#include "game/sg_dir_funcs.h"

struct O;
typedef void (O::*Fn)();

void SgDir_CallState(const SgDir *sgDir, SgDir *sgDir2)
{
    if (*((const Fn *)sgDir))
        (((O *)sgDir2)->**((const Fn *)sgDir))();
}
