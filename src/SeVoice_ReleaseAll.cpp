extern "C" void sceSsVoiceAllKeyOff(void);
extern "C" void SeVoice_Clear(void);

extern "C" void SeVoice_ReleaseAll(void)
{
    sceSsVoiceAllKeyOff();
    SeVoice_Clear();
}
