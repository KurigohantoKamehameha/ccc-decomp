typedef struct Sound { char pad0[0x1C]; int f1C; char pad1[0x5C - 0x20]; int f5C; char pad2[0x19C60 - 0x60]; unsigned char master; unsigned char voice; } Sound;
int At3_IsPlaying(int);
void At3_SetVolume(int, int);
void Sound_SetVoiceLevel(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0) r = v;
    }
    s->voice = r;
    if (At3_IsPlaying(1)) At3_SetVolume(1, (int)(s->f5C * (s->voice / 10.0f)));
}
