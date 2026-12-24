#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"

void SeVoice_ReleaseAll(void)
{
    sceSsVoiceAllKeyOff();
    SeVoice_Clear();
}
