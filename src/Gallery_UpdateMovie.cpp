#include "game/gallery.h"

extern "C" {
typedef struct VoiceBank
{
    char pad00[0x20];
    int id;
} VoiceBank;

typedef struct GallerySound
{
    int f0;
    VoiceBank bank;
} GallerySound;

extern GallerySound *g_Sound;
extern int Sound_PlayVoice(void *, int, int, unsigned char, int, int);
extern const char s_movie_demo_02d_pmf[1], Gallery_UpdateSelect_method[1];
extern void Gallery_SetPhase(GallerySequence *, int);
extern void Gallery_SetState(GallerySequence *, const void *, int);
extern void Sound_StopVoice(GallerySound *, int, int);
extern void Movie_Play(char *);
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);

void Gallery_UpdateMovie(Gallery *gallery)
{
    switch (gallery->sequence.phase) {
    case 0:
        gallery->delay = 30;
        Gallery_SetPhase(&gallery->sequence, 1);
        break;
    case 1:
        if (--gallery->delay <= 0) {
            VoiceBank *bank = &g_Sound->bank;
            gallery->voiceId = bank->id;
            Sound_StopVoice(g_Sound, 0, 0);
            Gallery_SetPhase(&gallery->sequence, 2);
        }
        break;
    case 2: {
        char path[128];
        GallerySelection *selection = &gallery->sequence.selection;
        int voice = selection->voice;
        memset(path, 0, sizeof(path));
        sprintf(path, s_movie_demo_02d_pmf, voice);
        Movie_Play(path);
        Gallery_SetPhase(&gallery->sequence, 3);
        break;
    }
    case 3: {
        int id = gallery->voiceId;
        int play = 1;
        Sound_PlayVoice(g_Sound, id, 0, play, 30, 127);
        Gallery_SetState(&gallery->sequence, Gallery_UpdateSelect_method, 0);
        break;
    }
    }
}
}
