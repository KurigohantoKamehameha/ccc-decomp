typedef struct Sound { char pad0[0x1C]; int f1C; char pad1[0x5C - 0x20]; int f5C; char pad2[0x19C60 - 0x60]; unsigned char master; unsigned char voice; } Sound;
int func_08910440(int);
void func_0891052C(int, int);
void func_08913094(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0) r = v;
    }
    s->voice = r;
    if (func_08910440(1)) func_0891052C(1, (int)(s->f5C * (s->voice / 10.0f)));
}
