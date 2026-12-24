extern "C" void Sound_StopStream(void *);
extern "C" void Sound_FadeOutStreams(void *, int);

extern "C" void Sound_SilenceStreams(void *o)
{
    Sound_StopStream(o);
    Sound_FadeOutStreams(o, 0);
}
