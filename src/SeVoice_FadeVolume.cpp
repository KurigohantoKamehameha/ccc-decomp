#include "game/sound.h"
#include "game/se_voice_funcs.h"
#include "game/se_globals.h"

extern "C" {
void func_0899B81C(int, int);
void func_0899B93C(int, int);

void SeVoice_FadeVolume(int p0, int p1, int p2)
{
    int i = SeVoice_Find(p0);
    if (i == -1)
        return;
    i = i * 0x2C;
    if (p2 == 0) {
        SeVoices *p;
        func_0899B81C(((SeVoices *)(((char *)g_SeVoices) + i))->voices[0].handle, p1);
        func_0899B93C(((SeVoices *)(((char *)g_SeVoices) + i))->voices[0].handle, p1);
        p = (SeVoices *)(((char *)g_SeVoices) + i);
        p->voices[0].volume = p1;
        p->voices[0].targetVolume = p1;
        return;
    }
    {
        SeVoices *p = (SeVoices *)(((char *)g_SeVoices) + i);
        float inv = 1.0f / (float)p2;
        p->voices[0].fade = p2 | 0x30000;
        p->voices[0].current = 0.0f;
        p->voices[0].step = inv;
        p->voices[0].targetVolume = p1;
        p->voices[0].startVolume = p->voices[0].volume;
    }
}
}
