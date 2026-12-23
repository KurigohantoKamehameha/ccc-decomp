extern "C" {
struct Track { char p[0xC]; int fC; };
struct E { char p[24]; };
struct Set { E a[5], b[5], c[5]; };
struct S { char p[0x3F0]; char anim[0x5F4]; void *f9E4; char q[8]; Set *set; int f9F4, a, b, c, mode; };
extern const char D_089A832C[1], D_089A8090[1], D_089A8080[1], D_089A8334[1], D_089A8088[1];
void Model_SetMaterialTexture(void *, const char *, void *);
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
                Model_SetMaterialTexture(s->anim, D_089A8334, &s->set->a[a]);
            if (b >= 0)
                Model_SetMaterialTexture(s->anim, D_089A832C, &s->set->b[b]);
            if (c >= 0)
                Model_SetMaterialTexture(s->anim, D_089A8090, &s->set->c[c]);
            Track *k1 = Model_FindTextureLike(s->anim, D_089A8080);
            Track *k2 = Model_FindTextureLike(s->anim, D_089A832C);
            Track *k3 = Model_FindTextureLike(s->anim, D_089A8090);
            if (s->f9E4)
                CostumePalettes_Copy(s->f9E4, Val(k1), Val(k2), Val(k3));
        }
        break;
    case 1:
        if (s->set) {
            if (a >= 0)
                Model_SetMaterialTexture(s->anim, D_089A8334, &s->set->a[a]);
            if (b >= 0)
                Model_SetMaterialTexture(s->anim, D_089A8088, &s->set->b[b]);
            int zero = 0;
            Track *k1 = Model_FindTextureLike(s->anim, D_089A8080);
            Track *k2 = Model_FindTextureLike(s->anim, D_089A8088);
            if (s->f9E4)
                CostumePalettes_Copy(s->f9E4, Val(k1), Val(k2), zero);
        }
        break;
    }
}
}
