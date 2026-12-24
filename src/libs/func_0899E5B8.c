typedef unsigned char u8;
typedef struct { u8 f0; signed char f1; char a[6]; u8 f8, f9, fA, fB; int fC; char b[0x1C]; int f2C, f30, f34; u8 f38; char c[3]; int f3C; u8 f40; char d[0xB]; signed char f4C; u8 f4D; signed char f4E; char e[0xE]; u8 f5D; char f[2]; u8 f60, f61, f62, f63; int f64; } V;
extern unsigned D_08AF4EC0; extern V D_08AF4ED4[];
extern void func_0899E828(int, int, int, int, int *, int *);
extern int sceSasSetVolume(int, int, int, int, int), func_0899B524(int, int, int, int, int);
extern int sceSasSetPitch(int, int);
extern int sceSsNote2Pitch(int, short, int, short);
static inline unsigned scale(unsigned a, unsigned b) { return (unsigned)(a * b) / 44100; }
void func_0899E5B8(void)
{
    unsigned i; int n = 0; int vl, vr, wl, wr;
    for (i = 0; i < D_08AF4EC0; i++) {
        
#define v (&D_08AF4ED4[i])

        if (v->f1 != 0) {
        if (v->f8 == v->f60) if (v->f9 == v->f61) if (v->fA == v->f62) if (v->fB == v->f63) goto skip;
        {
            func_0899E828(v->f34, v->f60, v->f38, v->f61, &vl, &vr);
            func_0899E828(v->f3C, v->f62, v->f40, v->f63, &wl, &wr);
            sceSasSetVolume(i, vl, vr, wl, wr);
            func_0899B524(i, vl, vr, wl, wr);
            v->f8 = v->f60; v->f9 = v->f61; v->fA = v->f62; v->fB = v->f63;
        }
    skip:
        if (v->fC != v->f64) {
            int p;
            if (v->f5D == 0xFF) p = v->f30;
            else { p = sceSsNote2Pitch(v->f4D, v->f4E * 127 / 100, v->f5D, v->f4C * 127 / 100); p = scale(v->f2C, p); }
            p += v->f64;
            if (p > 0x4000) p = 0x4000; if (p < 1) p = 1;
            sceSasSetPitch(v->f0, p);
            v->fC = v->f64;
        } }
    }
}
