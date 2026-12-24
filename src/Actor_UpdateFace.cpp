#include "game/funcs.h"
extern "C" int Actor_UpdateBlink();
extern "C" int func_0880B2B0(int);
extern "C" int Actor_UpdateFace(int p0)
{
    Actor_UpdateBlink();
    Actor_UpdateMouth((void *)(p0));
    int result = func_0880B2B0(p0);
    return result;
}
