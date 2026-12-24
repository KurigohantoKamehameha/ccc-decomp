#include "game/sound.h"
#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"
#include "game/se_globals.h"

extern "C" {
int func_0899B6F8(int);
#define CH(o) ((SeVoices *)(((char *)g_SeVoices) + (o)))

void Sound_StopNote(int id, int n)
{
    int i = SeVoice_Find(id);
    SeVoices *c;
    if (i == -1)
        return;
    i *= 0x2C;
    c = CH(i);
    if (n > 0) {
        c->voices[0].targetVolume = 0;
        c->voices[0].startVolume = c->voices[0].volume;
        c->voices[0].fade = n | (n > 0 ? 0x40000 : 0x80000);
        c->voices[0].current = 0.0f;
        c->voices[0].step = n > 0 ? 1.0f / n : 0.0f;
    } else {
        int r = sceSsNoteOff(0, c->voices[0].tone, id);
        if (r == 0)
            r = func_0899B6F8(CH(i)->voices[0].handle);
        if (r)
            CH(i)->voices[0].used = 0;
    }
}
}
