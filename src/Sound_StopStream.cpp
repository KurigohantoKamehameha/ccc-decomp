#include "game/sound.h"

extern "C" void SeVoice_ReleaseAll(void);

extern "C" void Sound_StopStream(Sound *s)
{
    SeVoice_ReleaseAll();
    s->queueDelay = -1;
    s->queuedSe = -1;
    s->queuedSingle = 0;
    s->queuedFade = 0;
    s->queuedVolume = 0x7F;
    s->queuedPan = 0x40;
}
