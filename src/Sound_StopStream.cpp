#include "game/sound.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"

void Sound_StopStream(Sound *s)
{
    SeVoice_ReleaseAll();
    s->queueDelay = -1;
    s->queuedSe = -1;
    s->queuedSingle = 0;
    s->queuedFade = 0;
    s->queuedVolume = 0x7F;
    s->queuedPan = 0x40;
}
