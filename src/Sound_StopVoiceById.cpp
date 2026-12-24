#ifdef __cplusplus
extern "C" {
#endif
void Sound_StopVoice(int, int, int);
int Sound_IsVoicePlaying(void *, int);

void Sound_StopVoiceById(int arg0, int arg1, int arg2)
{
    if (Sound_IsVoicePlaying((void *)arg0, arg1) != 0) {
        Sound_StopVoice(arg0, (*(int *)((char *)((arg0 + (arg1 * 4))) + 0x468)), arg2);
    }
}

#ifdef __cplusplus
}
#endif
