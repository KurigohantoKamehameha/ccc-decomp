#include "game/sound.h"

extern "C" void SeVoice_ReleaseBankNotes(int);

extern "C" void Sound_StopBank(Sound *o, int i)
{
    if (i < 0 || i > 0xF0)
        return;
    if (o->banks[i] == -1)
        return;
    SeVoice_ReleaseBankNotes(o->banks[i]);
}
