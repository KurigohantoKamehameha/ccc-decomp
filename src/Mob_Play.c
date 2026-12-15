typedef struct Mob { unsigned int flags; } Mob;
int func_088E6984(Mob *, int, int, int);
void func_088E5DB4(Mob *, int);
int Mob_Play(Mob *m, int anim, int frame, int loop)
{
    int r;
    if (loop) {
        m->flags |= 0x20;
        loop = 0;
        r = func_088E6984(m, anim, frame, loop);
        if (m == 0) goto fail;
        func_088E5DB4(m, -1);
        return r;
    }
    m->flags &= ~0x20;
    return func_088E6984(m, anim, frame, 0);
fail:
    return 0;
}
