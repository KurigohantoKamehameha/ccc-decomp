typedef struct SeEntry { int bank; int a; int b; } SeEntry;
typedef struct Sound { char pad0[0xA4]; int banks[0xF1]; } Sound;
extern SeEntry g_SeTable[0x351];
int Sound_PlaySe(Sound *s, int bank, int a, int b, unsigned char c, int d, int e, int f);
int Sound_PlaySeIndex(Sound *s, int id, unsigned char c, int d, int e, int f)
{
    if (id >= 0 && id < 0x351) {
        SeEntry se = g_SeTable[id];
        if (s->banks[se.bank] != -1)
            return Sound_PlaySe(s, se.bank, se.a, se.b, c, d, e, f);
    }
    return 0;
}
