struct K { union { int i[13]; struct { int f0; float f4, f8, fC, f10, f14, f18, f1C; int f20, f24, f28, f2C, f30; }; }; };
struct H { short f0; int f4; };
struct O { int f0; char p4[0x24]; float f28; char p2C[0xC0 - 0x2C]; int *fC0; };
extern "C" { int Mob_GetTrackLength(O *, H *, int); void Mob_FindKeys(O *, H *, int, K **, K **, int, int *, int *); void Mob_LerpKey(O *, K *, K *, K *, float, float); void Mob_LerpWideKey(O *, K *, K *, K *, float, float); }
inline int Min(int a, int b) { return a < b ? a : b; }
inline void Sc(float *v, float m) { v[0] *= m; v[1] *= m; }
inline void Sc2(K &v, float m) { v.f4 *= m; v.f8 *= m; }
extern "C" K *Mob_SampleTrack(O *s, K *o, H *h, int k, int t)
{
    K *a;
    K *b;
    int i0 = 0;
    int i1 = 0;
    K kk;
    if (!(k < h->f4)) return 0;
    if (s->fC0 && s->fC0[k] == 0) return 0;
    int len = Mob_GetTrackLength(s, h, k) << 8;
    t = len < t ? len : t;
    Mob_FindKeys(s, h, k, &a, &b, t, &i0, &i1);
    if (!a) a = b;
    if (a && b) {
        int t1 = b->f0 + i1;
        int t0 = a->f0 + i0;
        float dur = t1 - t0;
        if (dur == 0.0f) dur = 1.0f;
        dur *= 256.0f;
        float rem = t - (t0 << 8);
        if (h->f0 & 2)
        Mob_LerpKey(s, &kk, a, b, dur, rem);
        else
        Mob_LerpWideKey(s, &kk, a, b, dur, rem);
        kk.f14 = a->f14 + (b->f14 - a->f14) / dur * rem;
        kk.f18 = (b->f0 + i1) << 8 == t ? b->f18 : a->f18;
        if ((b->f0 + i1) << 8 == t) {
            kk.f20 = b->f20;
            kk.f24 = b->f24;
        } else {
            kk.f20 = a->f20;
            kk.f24 = a->f24;
        }
        if ((s->f0 & 8) && (k == 0 || k == 1 || k == 2)) {
            kk.f4 *= s->f28;
            kk.f8 *= s->f28;
        }
        if (kk.f4 == o->f4 && kk.f8 == o->f8 && kk.fC == o->fC && kk.f10 == o->f10 && kk.f14 == o->f14 && kk.f18 == o->f18 && kk.f1C == o->f1C) {
            o->f30 = kk.f30 | (o->f30 & 0x10000);
            o->f28 = kk.f28;
            o->f2C = kk.f2C;
            o->f20 = kk.f20;
            o->f24 = kk.f24;
        } else {
            *o = kk;
            o->f30 |= 0x10000;
        }
    } else {
        o->f30 |= 0x10000;
    }
    return a;
}
