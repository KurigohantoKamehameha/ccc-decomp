#include "game/sound.h"



#ifdef __cplusplus
extern "C" {
#endif
void Sound_StopAt3(int);
void Sound_FadeOutStreams(struct Sound *s, int frames) {
    int i;
    for (i = 0; i < 2; i++) {
        if (frames == 0) {
            Sound_StopAt3(i);
            s->channels[i].voiceId = -1;
        } else {
            s->fades[i].mode = 1;
            s->fades[i].value = 0.0f;
            s->fades[i].step = 1.0f / (float)frames;
        }
    }
}
#ifdef __cplusplus
}
#endif
