struct Item { char pad[0xDD]; signed char fDD; };
struct S { int f0; short f4; unsigned short f6; short f8[33]; unsigned char f4A; };
void EffectTrack_CreateEmitters(struct S *, int);
struct Item *EmitterPool_Get(short);
int EffectTrack_UpdateEmitters(struct S *, float);
int EffectTrack_Update(struct S *s, unsigned int a1, int v, float c) {
    if (a1 >= s->f6) {
        if (!(s->f4 & 1)) {
            int j = 0; int i; int best; int lo; struct Item *it;
            short t;
            EffectTrack_CreateEmitters(s, v);
            for (i = 0; i < s->f4A - 1; i++) {
                it = EmitterPool_Get(s->f8[i]);
                if (it) {
                    lo = it->fDD;
                    best = i;
                    for (j = i + 1; j < s->f4A; j++) {
                        struct Item *it = EmitterPool_Get(s->f8[j]);
                        if (it && it->fDD < lo) {
                            lo = it->fDD;
                            best = j;
                        }
                    }
                    t = s->f8[i];
                    s->f8[i] = s->f8[best];
                    s->f8[best] = t;
                }
            }
        }
        if (s->f4A == 0) return 0;
        EffectTrack_UpdateEmitters(s, c);
    }
    return 1;
}
