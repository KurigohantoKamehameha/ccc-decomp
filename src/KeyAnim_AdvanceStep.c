struct Key { unsigned short frame; char jump; char pad; int tag; };
struct Anim { float time; char flags; unsigned char idx; };
extern int g_EffectTag;
struct Key *KeyAnim_GetKey(void *, unsigned char, int);
struct Key *KeyAnim_AdvanceStep(struct Anim *a, void *p1, unsigned char p2, float dt) {
    struct Key *ret = 0;
    if ((a->flags & 1) && !(a->flags & 0x10) && a->time < 16384.0f) {
        struct Key *k = KeyAnim_GetKey(p1, p2, a->idx + 1);
        if (!(a->time < (float)k->frame)) {
            struct Key *kcur = KeyAnim_GetKey(p1, p2, a->idx);
            if (kcur->jump >= 0 && kcur->tag == 0 && kcur->tag == g_EffectTag) {
                struct Key *k2 = KeyAnim_GetKey(p1, p2, kcur->jump);
                a->time = (float)k2->frame;
                a->idx = kcur->jump;
            } else {
                a->idx++;
            }
            a->flags |= 2;
        } else {
            a->flags &= ~2;
            if (k->frame == 0x4000) {
                a->flags |= 0x10;
            }
        }
        a->time += dt;
        ret = KeyAnim_GetKey(p1, p2, a->idx);
    }
    return ret;
}
