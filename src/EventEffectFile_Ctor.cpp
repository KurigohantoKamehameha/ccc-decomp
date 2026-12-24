#include "game/event_file.h"

extern "C" EventEffectFile *EventEffectFile_Ctor(EventEffectFile *p0)
{
    p0->pak = -1;
    p0->data = 0;
    p0->id = -1;
    return p0;
}
