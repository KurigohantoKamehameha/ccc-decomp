extern unsigned short D_08A272F4[12], D_08A2730C[128];
unsigned short sceSsNote2Pitch(unsigned short root, short rootFine, unsigned short note, short fine)
{
    short oct, semi; int f; int q; int m; unsigned p;
    f = (short)fine + (short)rootFine;
    q = f / 128; f -= q * 128;
    m = q + (unsigned short)note; m = m - (unsigned short)root;
    oct = (short)m / 12 - 2; semi = (short)m % 12;
    if (semi < 0 || (semi == 0 && f < 0)) { semi += 12; oct--; }
    if (f < 0) { semi = semi + q - 1; f = f + q * 128 + 128; }
    p = (D_08A272F4[semi] * D_08A2730C[f]) >> 16;
    if (oct < 0) { p += 1 << (-oct - 1); p >>= -oct; } return p;
}
