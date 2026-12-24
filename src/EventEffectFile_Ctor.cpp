#include "game/event_file.h"

extern "C" EventEffectFile *EventEffectFile_Ctor(EventEffectFile *eventEffectFile)
{
    eventEffectFile->pak = -1;
    eventEffectFile->data = 0;
    eventEffectFile->id = -1;
    return eventEffectFile;
}
