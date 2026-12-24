#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"

int SeVoice_BindBank(int a, int b, int c)
{
    return sceSsBindSoundData(a, b, c);
}
