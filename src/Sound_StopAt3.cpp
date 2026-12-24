extern "C" unsigned char g_At3Stopping[];
extern "C" int g_At3States[];
extern "C" int At3_IsPlaying(int);

extern "C" void Sound_StopAt3(int i)
{
    if (At3_IsPlaying(i)) {
        g_At3Stopping[i] = 1;
        g_At3States[i] = 0;
    }
}
