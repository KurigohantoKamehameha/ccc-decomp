// The English version writes what is said where the original only has a voice. Without it these functions do nothing.
#ifndef PORT_SUBTITLES_H
#define PORT_SUBTITLES_H

#ifdef __cplusplus
extern "C" {
#endif

// A voice or a sound effect starts.
void Subtitles_ShowVoice(int channel, const char *name);
void Subtitles_ShowSe(int bank, int tone);
// Some lines belong only to a battle, and others are left out while a scene speaks for itself.
void Subtitles_SetBattle(int isBattle);
void Subtitles_NoteScene(void);
// The lines of the profile screen fade with its text.
void Subtitles_SetProfileAlpha(int alpha);
// Called for every step
void Subtitles_Draw(void);

#ifdef __cplusplus
}
#endif

#endif
