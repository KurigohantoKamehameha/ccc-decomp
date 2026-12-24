extern "C" {
struct Track { char p[0xC]; int fC; };
struct E { char p[24]; };
struct Set { E a[5], b[5], c[5]; };
struct S { char p[0x3F0]; char anim[0x5F4]; void *costumePack; char q[8]; Set *set; int f9F4, a, b, c, mode; };
extern const char s_leg[1], s_pants[1], s_glass[1], s_ankle[1], s_hand[1];
void Model_ReplaceTexture(void *, const char *, void *);
Track *Model_FindTextureLike(void *, const char *);
void CostumePalettes_Copy(void *, int, int, int);
inline int Val(Track *t) { return t ? t->fC : 0; }
void Actor_ApplyCostumeTextures(S *s)
{
    int a = s->a, b = s->b, c = s->c, mode = s->mode;
    switch (mode) {
    case 0:
        if (s->set) {
            if (a >= 0)
                Model_ReplaceTexture(s->anim, s_ankle, &s->set->a[a]);
            if (b >= 0)
                Model_ReplaceTexture(s->anim, s_leg, &s->set->b[b]);
            if (c >= 0)
                Model_ReplaceTexture(s->anim, s_pants, &s->set->c[c]);
            Track *k1 = Model_FindTextureLike(s->anim, s_glass);
            Track *k2 = Model_FindTextureLike(s->anim, s_leg);
            Track *k3 = Model_FindTextureLike(s->anim, s_pants);
            if (s->costumePack)
                CostumePalettes_Copy(s->costumePack, Val(k1), Val(k2), Val(k3));
        }
        break;
    case 1:
        if (s->set) {
            if (a >= 0)
                Model_ReplaceTexture(s->anim, s_ankle, &s->set->a[a]);
            if (b >= 0)
                Model_ReplaceTexture(s->anim, s_hand, &s->set->b[b]);
            int zero = 0;
            Track *k1 = Model_FindTextureLike(s->anim, s_glass);
            Track *k2 = Model_FindTextureLike(s->anim, s_hand);
            if (s->costumePack)
                CostumePalettes_Copy(s->costumePack, Val(k1), Val(k2), zero);
        }
        break;
    }
}
}
