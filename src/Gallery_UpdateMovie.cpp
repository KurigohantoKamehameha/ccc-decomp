#include "game/screen_state.h"
#include "game/gallery.h"
#include "game/gallery_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
typedef struct VoiceBank {
    char pad00[0x20];
    int id;
} VoiceBank;

typedef struct GallerySound {
    int f0;
    VoiceBank bank;
} GallerySound;

extern GallerySound *g_Sound;
extern const char s_movie_demo_02d_pmf[1];
extern const ScreenStateFunc Gallery_UpdateSelect_method;

void Gallery_UpdateMovie(Gallery *gallery)
{
    switch (gallery->sequence.phase) {
    case 0:
        gallery->delay = 30;
        Gallery_SetPhase((ScreenState *)&gallery->sequence, 1);
        break;
    case 1:
        if (--gallery->delay <= 0) {
            VoiceBank *bank = &g_Sound->bank;
            gallery->voiceId = bank->id;
            Sound_StopVoice((Sound *)g_Sound, 0, 0);
            Gallery_SetPhase((ScreenState *)&gallery->sequence, 2);
        }
        break;
    case 2: {
        char path[128];
        GallerySelection *selection = &gallery->sequence.selection;
        int voice = selection->voice;
        memset(path, 0, sizeof(path));
        sprintf(path, s_movie_demo_02d_pmf, voice);
        Movie_Play((int)path);
        Gallery_SetPhase((ScreenState *)&gallery->sequence, 3);
        break;
    }
    case 3: {
        int id = gallery->voiceId;
        int play = 1;
        Sound_PlayVoice((SoundView *)g_Sound, id, 0, play, 30, 127);
        Gallery_SetState((ScreenState *)&gallery->sequence, Gallery_UpdateSelect_method, 0);
        break;
    }
    }
}
}
