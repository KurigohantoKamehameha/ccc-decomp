#include "game/sound.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"

void Sound_StopBank(Sound *o, int i)
{
    if (i < 0 || i > 0xF0)
        return;
    if (o->banks[i] == -1)
        return;
    SeVoice_ReleaseBankNotes(o->banks[i]);
}
