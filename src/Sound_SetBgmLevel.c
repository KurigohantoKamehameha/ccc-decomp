typedef struct Sound { char pad0[0x1C]; int f1C; char pad1[0x19C60 - 0x20]; unsigned char master; } Sound;
int At3_IsPlaying(int);
void At3_SetVolume(int, int);
void Sound_SetBgmLevel(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0) r = v;
    }
    s->master = r;
    if (At3_IsPlaying(0)) At3_SetVolume(0, (int)(s->f1C * (s->master / 10.0f)));
}
