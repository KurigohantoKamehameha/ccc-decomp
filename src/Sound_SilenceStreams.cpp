struct Sound;
extern "C" void Sound_StopStream(void *);
extern "C" void Sound_FadeOutStreams(void *, int);

extern "C" void Sound_SilenceStreams(Sound *sound)
{
    Sound_StopStream(sound);
    Sound_FadeOutStreams(sound, 0);
}
