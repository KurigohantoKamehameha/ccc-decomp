typedef struct Sound { char pad0[0x1C]; int f1C; char pad1[0x19C60 - 0x20]; unsigned char master; } Sound;
int func_08910440(int);
void func_0891052C(int, int);
void func_08912FF4(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0) r = v;
    }
    s->master = r;
    if (func_08910440(0)) func_0891052C(0, (int)(s->f1C * (s->master / 10.0f)));
}
