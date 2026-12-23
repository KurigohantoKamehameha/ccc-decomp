struct I { int v; I(int x) : v(x) {} };
struct E { char p[0x48]; short id; };
extern "C" E *EffectTrackPool_Take(void);
extern "C" void EffectTrack_Setup(E *, int, int);
extern "C" int EffectTrackPool_New(int a, int b)
{
    I hb(b);
    I ha(a);
    E *e = EffectTrackPool_Take();
    b = hb.v;
    a = ha.v;
    if (e) {
        EffectTrack_Setup(e, a, b);
        return e->id;
    }
    return -1;
}
