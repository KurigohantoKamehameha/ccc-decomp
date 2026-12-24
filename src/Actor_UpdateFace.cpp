#include "game/funcs.h"
extern "C" int Actor_UpdateBlink();
extern "C" int Actor_UpdateAnimPaks(int);
extern "C" int Actor_UpdateFace(int p0)
{
    Actor_UpdateBlink();
    Actor_UpdateMouth((void *)(p0));
    int result = Actor_UpdateAnimPaks(p0);
    return result;
}
