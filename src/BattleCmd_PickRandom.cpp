extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" int BattleCmd_PickRandom(int any, int skip)
{
    Rng r;
    int ret;
    if (any == 0) {
        ret = r.next() % 3 + 1;
    } else {
        int c[3];
        int i, n, v;
        for (i = 0; i < 3; i++) c[i] = 0;
        n = 0;
        for (i = 0; i < 3; i++) if (i + 1 != skip) c[n++] = i + 1;
        ret = c[r.next() % n];
    }
    return ret;
}
