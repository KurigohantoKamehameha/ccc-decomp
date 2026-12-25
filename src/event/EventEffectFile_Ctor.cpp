#include "game/event_file.h"
#include "game/event_effect_file_funcs.h"

EventEffectFile *EventEffectFile_Ctor(EventEffectFile *eventEffectFile)
{
    eventEffectFile->pak = -1;
    eventEffectFile->data = 0;
    eventEffectFile->id = -1;
    return eventEffectFile;
}
