#include "game/sound.h"


extern "C" {
int Sound_IsStreamPlaying(struct Sound *, int);
void At3_SetVolume(int, int);
}
inline unsigned char BaseVolume(struct Sound *s, int ch) { return ch == 0 ? s->bgmVolume : s->seVolume; }
extern "C" void Sound_ApplyStreamVolume(struct Sound *s, int ch, int vol) {
    if (Sound_IsStreamPlaying(s, ch)) {
        At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f)));
        ((struct SoundChannel *)&s->bankList)[ch].volume = (int)((float)vol * 0.25f);
    }
}
