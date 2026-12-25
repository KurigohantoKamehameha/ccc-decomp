#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound.h"

extern "C" {
extern SeVoices *g_SeVoices;

void SeVoice_UpdateFinished(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (g_SeVoices->voices[i].used) {
            int status = sceSsVoiceGetStatus(g_SeVoices->voices[i].handle);
            if (status < 0 || status == 1)
                g_SeVoices->voices[i].used = 0;
        }
    }
}
}
