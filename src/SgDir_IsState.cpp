#include "game/screen_state.h"
struct SgDir;
struct O;
extern "C" bool SgDir_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool SgDir_IsState(SgDir *sgDir, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return SgDir_StateRefEquals((O *)sgDir, &x);
}
