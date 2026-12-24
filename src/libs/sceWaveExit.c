extern int D_08AF35CC, D_08AF4858, D_08AF4860, D_08AF4864;
extern int D_08AF486C[3];
extern int sceAudioChRelease(int);

int sceWaveExit(void)
{
    if (D_08AF35CC != 1)
        return 0x80440002;
    sceAudioChRelease(D_08AF4858);
    sceAudioChRelease(D_08AF486C[0]);
    sceAudioChRelease(D_08AF486C[1]);
    sceAudioChRelease(D_08AF486C[2]);
    D_08AF4860 = 0;
    D_08AF4864 = 0;
    D_08AF35CC = 0;
    return 0;
}
